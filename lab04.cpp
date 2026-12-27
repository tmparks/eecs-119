//* Write a C++ program for the instructions in the file lab04.md

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

    constexpr int defaultWidth = 40;
    constexpr int minimumWidth = 30;
    constexpr int maximumWidth = 99;
    constexpr int maximumSpacing = 9;
    constexpr int paragraphFirstLineIndent = 5;

    struct ParagraphState {
        int width = defaultWidth;
        int spacing = 0;
        int indent = 0;
        int margin = 0;
        bool justify = false;
    };

    struct ParagraphConfig {
        bool start = false;
        bool pp = false;
        bool lp = false;
        bool ip = false;
        int ipIndent = 0;
        std::string ipLabel;
    };

    struct CommandInput {
        std::string command;
        std::string rest;
    };

    struct JustificationMetrics {
        int wordLength;
        int gaps;
    };

    auto trim(const std::string& text) -> std::string {
        std::size_t first = 0;
        std::size_t last = text.size();
        while (first < last
               && std::isspace(static_cast<unsigned char>(text.at(first))) != 0) {
            ++first;
        }
        while (last > first
               && std::isspace(static_cast<unsigned char>(text.at(last - 1)))
                       != 0) {
            --last;
        }
        return text.substr(first, last - first);
    }

    auto toInteger(const std::string& text) -> int {
        try {
            return std::stoi(text);
        }
        catch (...) {
            return -1;
        }
    }

    class Formatter {
    public:
        auto run() -> void;

    private:
        ParagraphState state_;
        ParagraphConfig nextParagraph_;
        bool inParagraph_ = false;
        bool inNoFormat_ = false;
        bool firstLineInParagraph_ = false;
        int previousParagraphSpacing_ = 0;
        std::vector<std::string> currentWords_;
        int currentLineIndent_ = 0;
        int paragraphIndentBase_ = 0;
        int paragraphFirstLineExtra_ = 0;
        bool paragraphHasLabel_ = false;
        std::string paragraphLabel_;
        int paragraphLabelIndent_ = 0;

        auto flushLine(bool isLastLine) -> void;
        auto startParagraph(const ParagraphConfig& config) -> void;
        auto setLineIndent(bool firstLine) -> void;
        auto processCommand(const std::string& line) -> void;
        auto processParagraphCommand(const CommandInput& input) -> void;
        auto processTextLine(const std::string& line) -> void;
        auto appendLinePrefix(std::string& output) const -> void;
        auto appendJustifiedWords(
                std::string& output, const JustificationMetrics& metrics) -> void;
        auto appendUnjustifiedWords(std::string& output) -> void;
        [[nodiscard]] auto calculateWordLength() const -> int;
        auto processNumericCommand(const CommandInput& input) -> void;
        auto processIpCommand(const std::string& rest) -> void;
    };

    auto Formatter::appendLinePrefix(std::string& output) const -> void {
        output.append(state_.margin, ' ');
        if (paragraphHasLabel_ && firstLineInParagraph_) {
            output += paragraphLabel_;
            const int remainingLabelIndent = std::max(
                    0,
                    paragraphLabelIndent_
                            - static_cast<int>(paragraphLabel_.size()));
            output.append(remainingLabelIndent, ' ');
        }
        else { output.append(currentLineIndent_, ' '); }
    }

    auto Formatter::calculateWordLength() const -> int {
        int wordLength = 0;
        for (const std::string& word : currentWords_) {
            wordLength += static_cast<int>(word.size());
        }
        return wordLength;
    }

    auto Formatter::appendJustifiedWords(
            std::string& output, const JustificationMetrics& metrics) -> void {
        int spaceNeeded = state_.width - currentLineIndent_ - metrics.wordLength;
        spaceNeeded = std::max(spaceNeeded, metrics.gaps);
        const int baseSpaces = spaceNeeded / metrics.gaps;
        int extraSpaces = spaceNeeded % metrics.gaps;
        for (std::size_t index = 0; index < currentWords_.size(); ++index) {
            output += currentWords_.at(index);
            if (index + 1 < currentWords_.size()) {
                const int spaces = baseSpaces + (extraSpaces > 0 ? 1 : 0);
                extraSpaces -= extraSpaces > 0 ? 1 : 0;
                output.append(spaces, ' ');
            }
        }
    }

    auto Formatter::appendUnjustifiedWords(std::string& output) -> void {
        for (std::size_t index = 0; index < currentWords_.size(); ++index) {
            output += currentWords_.at(index);
            if (index + 1 < currentWords_.size()) { output.push_back(' '); }
        }
    }

    auto Formatter::flushLine(bool isLastLine) -> void {
        if (currentWords_.empty()) { return; }

        std::string output;
        appendLinePrefix(output);
        const int wordLength = calculateWordLength();
        const int gaps = std::max(0, static_cast<int>(currentWords_.size()) - 1);

        if (state_.justify && !isLastLine && gaps > 0) {
            appendJustifiedWords(output, {.wordLength = wordLength, .gaps = gaps});
        }
        else { appendUnjustifiedWords(output); }

        std::cout << output << '\n';
        if (!isLastLine && state_.spacing > 0) {
            for (int index = 0; index < state_.spacing; ++index) {
                std::cout << '\n';
            }
        }
        currentWords_.clear();
    }

    auto Formatter::startParagraph(const ParagraphConfig& config) -> void {
        if (inParagraph_) {
            flushLine(true);
            if (previousParagraphSpacing_ >= 0) {
                const int blankLines = previousParagraphSpacing_ + 1;
                for (int index = 0; index < blankLines; ++index) {
                    std::cout << '\n';
                }
            }
            previousParagraphSpacing_ = state_.spacing;
        }

        inParagraph_ = true;
        firstLineInParagraph_ = true;
        paragraphIndentBase_ = state_.indent;
        paragraphFirstLineExtra_ = 0;
        paragraphHasLabel_ = false;
        paragraphLabel_.clear();
        paragraphLabelIndent_ = 0;

        if (config.pp) { paragraphFirstLineExtra_ = paragraphFirstLineIndent; }
        if (config.ip) {
            paragraphHasLabel_ = true;
            paragraphLabel_ = config.ipLabel;
            paragraphLabelIndent_ = config.ipIndent;
            paragraphIndentBase_ = config.ipIndent;
            paragraphFirstLineExtra_ = 0;
        }
    }

    auto Formatter::setLineIndent(bool firstLine) -> void {
        currentLineIndent_ = paragraphIndentBase_
                + (firstLine ? paragraphFirstLineExtra_ : 0);
        if (paragraphHasLabel_ && firstLine) {
            currentLineIndent_ = paragraphLabelIndent_;
        }
    }

    auto Formatter::processNumericCommand(const CommandInput& input) -> void {
        const int value = toInteger(input.rest);
        if (input.command == "W" && value >= minimumWidth
            && value <= maximumWidth) {
            state_.width = value;
        }
        else if (input.command == "SP" && value >= 0 && value <= maximumSpacing) {
            state_.spacing = value;
        }
        else if (input.command == "I" && value >= 0) { state_.indent = value; }
        else if (input.command == "M" && value >= 0) { state_.margin = value; }
    }

    auto Formatter::processIpCommand(const std::string& rest) -> void {
        std::istringstream labelInput(rest);
        int indent = -1;
        std::string labelText;
        labelInput >> indent;
        std::getline(labelInput, labelText);
        labelText = trim(labelText);
        if (!labelText.empty() && labelText.front() == '<'
            && labelText.back() == '>') {
            labelText = labelText.substr(1, labelText.size() - 2);
        }
        else { labelText.clear(); }
        if (indent >= 0 && !labelText.empty()) {
            ParagraphConfig config;
            config.start = true;
            config.ip = true;
            config.ipIndent = indent;
            config.ipLabel = labelText;
            if (!inParagraph_) { nextParagraph_ = config; }
            else { startParagraph(config); }
        }
    }

    auto Formatter::processParagraphCommand(const CommandInput& input) -> void {
        const std::string& command = input.command;
        if (command == "W" || command == "SP" || command == "I"
            || command == "M") {
            processNumericCommand(input);
            return;
        }
        if (command == "JST") {
            state_.justify = true;
            return;
        }
        if (command == "NJST") {
            state_.justify = false;
            return;
        }
        if (command == "PP" || command == "LP") {
            ParagraphConfig config;
            config.start = true;
            config.pp = command == "PP";
            config.lp = command == "LP";
            if (!inParagraph_) { nextParagraph_ = config; }
            else { startParagraph(config); }
            return;
        }
        if (command == "IP") { processIpCommand(input.rest); }
    }

    auto Formatter::processCommand(const std::string& line) -> void {
        const std::string text = line.substr(1);
        std::istringstream input(text);
        CommandInput commandInput;
        input >> commandInput.command;
        std::getline(input, commandInput.rest);
        commandInput.rest = trim(commandInput.rest);

        if (commandInput.command == "NF") {
            if (inParagraph_) { flushLine(true); }
            inNoFormat_ = true;
            return;
        }
        if (commandInput.command == "FI") { return; }

        processParagraphCommand(commandInput);
    }

    auto Formatter::processTextLine(const std::string& line) -> void {
        if (!inParagraph_) {
            if (nextParagraph_.start) {
                startParagraph(nextParagraph_);
                nextParagraph_ = {};
            }
            else {
                ParagraphConfig config;
                config.start = true;
                config.lp = true;
                startParagraph(config);
            }
        }

        if (currentWords_.empty()) { setLineIndent(firstLineInParagraph_); }

        std::istringstream input(line);
        std::string word;
        while (input >> word) {
            int currentLength = currentLineIndent_;
            if (!currentWords_.empty()) {
                currentLength += static_cast<int>(currentWords_.size()) - 1;
            }
            for (const std::string& currentWord : currentWords_) {
                currentLength += static_cast<int>(currentWord.size());
            }

            int wouldFit = currentLength;
            if (!currentWords_.empty()) { ++wouldFit; }
            wouldFit += static_cast<int>(word.size());
            if (wouldFit > state_.width) {
                flushLine(false);
                firstLineInParagraph_ = false;
                setLineIndent(false);
            }
            if (currentWords_.empty() && firstLineInParagraph_) {
                setLineIndent(true);
            }
            currentWords_.push_back(word);
        }
    }

    auto Formatter::run() -> void {
        std::ios::sync_with_stdio(false);
        std::cin.tie(nullptr);

        std::string line;
        while (std::getline(std::cin, line)) {
            if (inNoFormat_) {
                if (line.starts_with(".FI")) {
                    inNoFormat_ = false;
                    currentWords_.clear();
                }
                else { std::cout << line << '\n'; }
                continue;
            }

            if (!line.empty() && line.starts_with(".")) {
                processCommand(line);
                continue;
            }
            processTextLine(line);
        }

        if (!inNoFormat_ && !currentWords_.empty()) { flushLine(true); }
    }

} // namespace

auto main() -> int {
    Formatter formatter;
    formatter.run();
    return 0;
}
