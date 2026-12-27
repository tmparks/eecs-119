//* Write a C++ program for the instructions in the file lab08.md

//* Refactor the code in lab08.cpp to follow the guidelines in the file style-cpp.md

//* Fix missing include directives in the file lab08.cpp

//* Refactor the code in lab08.cpp to use features of C++20

//* Fix the errors in the file lab08.cpp

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

    constexpr std::size_t kMaxStudents = 100;
    constexpr std::size_t kMaxAssignments = 10;
    constexpr std::size_t kMaxStudentName = 30;
    constexpr std::size_t kMaxAssignmentName = 6;
    constexpr std::size_t kChangeItemPromptLimit = 20;

    auto read_binary_int16(std::ifstream& file, int16_t& value) -> void {
        std::array<char, sizeof(value)> bytes{};
        file.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        std::memcpy(&value, bytes.data(), bytes.size());
    }

    auto read_binary_int32(std::ifstream& file, int32_t& value) -> void {
        std::array<char, sizeof(value)> bytes{};
        file.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        std::memcpy(&value, bytes.data(), bytes.size());
    }

    auto write_binary_int16(std::ofstream& file, int16_t value) -> void {
        std::array<char, sizeof(value)> bytes{};
        std::memcpy(bytes.data(), &value, bytes.size());
        file.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    }

    auto write_binary_int32(std::ofstream& file, int32_t value) -> void {
        std::array<char, sizeof(value)> bytes{};
        std::memcpy(bytes.data(), &value, bytes.size());
        file.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    }

    struct Student {
        std::string name;
        std::array<int, kMaxAssignments> scores{};
    };

    struct Database {
        std::vector<std::string> assignment_names;
        std::vector<Student> students;
        bool started = false;
    };

    auto trim(std::string_view text) -> std::string {
        auto first = text.find_first_not_of(" \t\r\n");
        if (first == std::string_view::npos) { return {}; }
        auto last = text.find_last_not_of(" \t\r\n");
        return std::string{text.substr(first, last - first + 1)};
    }

    auto to_upper(std::string_view text) -> std::string {
        std::string result;
        result.reserve(text.size());
        std::ranges::transform(
                text,
                std::back_inserter(result),
                [](unsigned char character) -> char {
                    return static_cast<char>(std::toupper(character));
                });
        return result;
    }

    auto student_exists(const Database& database, std::string_view name) -> bool {
        const auto target = to_upper(name);
        return std::ranges::any_of(
                database.students, [&](const auto& student) -> bool {
                    return to_upper(student.name) == target;
                });
    }

    auto find_student(const Database& database, std::string_view name)
            -> std::size_t {
        const auto target = to_upper(name);
        auto iterator = std::ranges::find_if(
                database.students, [&](const auto& student) -> bool {
                    return to_upper(student.name) == target;
                });
        if (iterator == database.students.end()) {
            return database.students.size();
        }
        return std::distance(database.students.begin(), iterator);
    }

    auto assignment_exists(const Database& database, std::string_view name)
            -> bool {
        const auto target = to_upper(name);
        return std::ranges::any_of(
                database.assignment_names, [&](const auto& assignment) -> bool {
                    return to_upper(assignment) == target;
                });
    }

    auto find_assignment(const Database& database, std::string_view name)
            -> std::size_t {
        const auto target = to_upper(name);
        auto iterator = std::ranges::find_if(
                database.assignment_names, [&](const auto& assignment) -> bool {
                    return to_upper(assignment) == target;
                });
        if (iterator == database.assignment_names.end()) {
            return database.assignment_names.size();
        }
        return std::distance(database.assignment_names.begin(), iterator);
    }

    auto prompt_name(const std::string& prompt, std::size_t limit)
            -> std::string {
        while (true) {
            std::cout << prompt;
            std::cout.flush();

            std::string line;
            if (!std::getline(std::cin, line)) { return {}; }

            std::istringstream iss(line);
            std::string token;
            if (!(iss >> token)) { continue; }

            if (token.size() > limit) { token.resize(limit); }

            return token;
        }
    }

    auto prompt_int(const std::string& prompt) -> int {
        while (true) {
            std::cout << prompt;
            std::cout.flush();

            std::string line;
            if (!std::getline(std::cin, line)) { continue; }

            std::istringstream iss(line);
            int value = 0;
            if (iss >> value) { return value; }

            std::cout << "Bad integer, try again.\n";
        }
    }

    void command_new(Database& database) {
        database.assignment_names.clear();
        database.students.clear();
        database.started = true;

        std::cout << "NEW: enter student names one per line, END to finish\n";
        while (database.students.size() < kMaxStudents) {
            auto name = prompt_name("Student name: ", kMaxStudentName);
            if (to_upper(name) == "END") { break; }
            if (name.empty()) { continue; }
            if (student_exists(database, name)) {
                std::cout << "Duplicate student name.\n";
                continue;
            }
            database.students.push_back(
                    Student{.name = std::move(name), .scores = {}});
        }

        if (database.students.size() >= kMaxStudents) {
            std::cout << "Reached maximum number of students.\n";
        }
    }

    void command_edit(Database& database) {
        std::ifstream file("recdata", std::ios::binary);
        if (!file) {
            std::cout << "EDIT: cannot open recdata\n";
            return;
        }

        int16_t n_students = 0;
        int16_t n_assignments = 0;
        read_binary_int16(file, n_students);
        read_binary_int16(file, n_assignments);

        if (!file || n_students < 0
            || n_students > static_cast<int16_t>(kMaxStudents) || n_assignments < 0
            || n_assignments > static_cast<int16_t>(kMaxAssignments)) {
            std::cout << "EDIT: corrupted recdata\n";
            return;
        }

        database.assignment_names.clear();
        database.students.clear();

        for (int i = 0; i < n_assignments; ++i) {
            std::array<char, kMaxAssignmentName> buffer{};
            file.read(buffer.data(), buffer.size());
            std::string name{buffer.data(), buffer.size()};
            while (!name.empty() && name.back() == ' ') { name.pop_back(); }
            database.assignment_names.push_back(std::move(name));
        }

        for (int i = 0; i < n_students; ++i) {
            std::array<char, kMaxStudentName> buffer{};
            file.read(buffer.data(), buffer.size());
            std::string name{buffer.data(), buffer.size()};
            while (!name.empty() && name.back() == ' ') { name.pop_back(); }

            Student student_record;
            student_record.name = std::move(name);

            for (std::size_t j = 0; j < kMaxAssignments; ++j) {
                int32_t score = 0;
                read_binary_int32(file, score);
                student_record.scores.at(j) = score;
            }

            database.students.push_back(std::move(student_record));
        }

        if (!file.good() && !file.eof()) {
            std::cout << "EDIT: read error\n";
            return;
        }

        database.started = true;
    }

    void command_update(Database& database) {
        if (database.assignment_names.size() >= kMaxAssignments) {
            std::cout << "Cannot add more assignments.\n";
            return;
        }

        auto name = prompt_name("Assignment name: ", kMaxAssignmentName);
        if (name.empty()) { return; }

        if (assignment_exists(database, name)) {
            std::cout << "Duplicate assignment name. UPDATE aborted.\n";
            return;
        }

        database.assignment_names.push_back(name);
        const auto assignment_index = database.assignment_names.size() - 1;

        for (auto& student : database.students) {
            student.scores.at(assignment_index) =
                    prompt_int("Score for " + student.name + ": ");
        }
    }

    void command_change(Database& database) {
        auto item = prompt_name(
                "Change (student, assignment, grade): ", kChangeItemPromptLimit);
        const auto item_u = to_upper(item);

        if (item_u.find("STUDENT") != std::string::npos) {
            auto old_name =
                    prompt_name("Current student name: ", kMaxStudentName);
            const auto idx = find_student(database, old_name);
            if (idx == database.students.size()) {
                std::cout << "Student not found.\n";
                return;
            }
            auto new_name = prompt_name("New student name: ", kMaxStudentName);
            if (new_name.empty() || student_exists(database, new_name)) {
                std::cout << "Invalid new name.\n";
                return;
            }
            database.students.at(idx).name = std::move(new_name);
        }
        else if (item_u.find("ASSIGNMENT") != std::string::npos) {
            auto old_name =
                    prompt_name("Current assignment name: ", kMaxAssignmentName);
            const auto idx = find_assignment(database, old_name);
            if (idx == database.assignment_names.size()) {
                std::cout << "Assignment not found.\n";
                return;
            }
            auto new_name =
                    prompt_name("New assignment name: ", kMaxAssignmentName);
            if (new_name.empty() || assignment_exists(database, new_name)) {
                std::cout << "Invalid new name.\n";
                return;
            }
            database.assignment_names.at(idx) = std::move(new_name);
        }
        else if (item_u.find("GRADE") != std::string::npos) {
            auto student_name = prompt_name("Student name: ", kMaxStudentName);
            const auto student_index = find_student(database, student_name);
            if (student_index == database.students.size()) {
                std::cout << "Student not found.\n";
                return;
            }

            auto assignment_name =
                    prompt_name("Assignment name: ", kMaxAssignmentName);
            const auto assignment_index =
                    find_assignment(database, assignment_name);
            if (assignment_index == database.assignment_names.size()) {
                std::cout << "Assignment not found.\n";
                return;
            }

            std::cout
                    << "Current grade: "
                    << database.students.at(student_index).scores.at(assignment_index)
                    << "\n";
            database.students.at(student_index).scores.at(assignment_index) =
                    prompt_int("New grade: ");
        }
        else { std::cout << "Unknown change item.\n"; }
    }

    void command_type(const Database& database, std::ostream& out) {
        out << "Students: " << database.students.size() << "\n";
        out << "Assignments: " << database.assignment_names.size() << "\n";
        out << "Assignment names:";
        for (const auto& name : database.assignment_names) {
            out << " " << name;
        }
        out << "\n";

        for (const auto& student : database.students) {
            out << student.name;
            for (std::size_t j = 0; j < database.assignment_names.size(); ++j) {
                out << " " << student.scores.at(j);
            }
            out << "\n";
        }
    }

    void command_list(const Database& database) {
        std::ofstream out("chardata");
        if (!out) {
            std::cout << "LIST: cannot open chardata\n";
            return;
        }
        command_type(database, out);
        std::cout << "LIST written to chardata\n";
    }

    void command_save(const Database& database) {
        std::ofstream file("recdata", std::ios::binary | std::ios::trunc);
        if (!file) {
            std::cout << "SAVE: cannot open recdata\n";
            return;
        }

        const auto n_students = static_cast<int16_t>(database.students.size());
        const auto n_assignments =
                static_cast<int16_t>(database.assignment_names.size());

        write_binary_int16(file, n_students);
        write_binary_int16(file, n_assignments);

        for (const auto& asgn : database.assignment_names) {
            std::array<char, kMaxAssignmentName> buffer{};
            buffer.fill(' ');
            std::copy_n(
                    asgn.data(),
                    std::min(asgn.size(), kMaxAssignmentName),
                    buffer.data());
            file.write(buffer.data(), buffer.size());
        }

        for (const auto& student : database.students) {
            std::array<char, kMaxStudentName> buffer{};
            buffer.fill(' ');
            std::copy_n(
                    student.name.data(),
                    std::min(student.name.size(), kMaxStudentName),
                    buffer.data());
            file.write(buffer.data(), buffer.size());

            for (auto score : student.scores) {
                const auto sc32 = static_cast<int32_t>(score);
                write_binary_int32(file, sc32);
            }
        }

        if (!file.good()) { std::cout << "SAVE: write failed\n"; }
    }

    void command_help(std::string_view arg) {
        static const std::map<std::string, std::string> help_text = {
                {"NEW", "NEW - build a new database."},
                {"EDIT", "EDIT - load database from recdata."},
                {"UPDATE", "UPDATE - add assignment and grades."},
                {"CHANGE", "CHANGE - modify student/assignment/grade."},
                {"SAVE", "SAVE - persist database to recdata."},
                {"TYPE", "TYPE - display database on screen."},
                {"LIST", "LIST - write database to chardata."},
                {"HELP", "HELP - show this message."},
                {"QUIT", "QUIT - exit program."},
        };

        if (arg.empty()) {
            std::cout << "Commands: NEW EDIT UPDATE CHANGE SAVE TYPE LIST HELP "
                         "QUIT\n";
            std::cout << "Use HELP <command> for details.\n";
            return;
        }

        const auto key = to_upper(arg);
        if (auto iterator = help_text.find(key); iterator != help_text.end()) {
            std::cout << iterator->second << "\n";
            std::cout << "Usage: " << key << " ...\n";
            return;
        }

        std::cout << "Commands: NEW EDIT UPDATE CHANGE SAVE TYPE LIST HELP "
                     "QUIT\n";
        std::cout << "Use HELP <command> for details.\n";
    }

} // namespace

auto main() -> int {
    Database database;
    std::cout << "type 'HELP' help for instructions\n";

    for (std::string line;
         std::cout << "\nCommand: ", std::getline(std::cin, line);) {
        const auto trimmed = trim(line);
        if (trimmed.empty()) { continue; }

        std::istringstream iss(trimmed);
        std::string command;
        iss >> command;
        if (command.empty()) { continue; }
        std::string arg;
        iss >> arg;

        const auto ucmd = to_upper(command);
        if (!database.started && ucmd != "NEW" && ucmd != "EDIT"
            && ucmd != "HELP") {
            std::cout << "Session not started. Use NEW or EDIT first.\n";
            continue;
        }

        if (ucmd == "NEW") { command_new(database); }
        else if (ucmd == "EDIT") { command_edit(database); }
        else if (ucmd == "UPDATE") { command_update(database); }
        else if (ucmd == "CHANGE") { command_change(database); }
        else if (ucmd == "SAVE") { command_save(database); }
        else if (ucmd == "TYPE") { command_type(database, std::cout); }
        else if (ucmd == "LIST") { command_list(database); }
        else if (ucmd == "HELP") { command_help(arg); }
        else if (ucmd == "QUIT") {
            const auto answer =
                    prompt_name("Save before quitting? (yes/no): ", 4);
            const auto ans_u = to_upper(answer);
            if (ans_u == "YES" || ans_u == "Y") { command_save(database); }
            break;
        }
        else { std::cout << "Illegal command.\n"; }
    }

    return 0;
}
