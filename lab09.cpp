//* Write a C++20 program for the instructions in the file lab09.md
//* and follow the guidelines in the file style-cpp.md

//* Unlike the "C" command, the "l" command should not list polygons

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <list>
#include <sstream>
#include <string>
#include <vector>

namespace {

    struct Point {
        double x{0.0};
        double y{0.0};
    };

    struct Polygon {
        std::list<Point> points;
    };

    struct Scene {
        std::vector<Polygon> polygons;
    };

    auto distance(const Point& from_point, const Point& to_point) -> double {
        const double delta_x = from_point.x - to_point.x;
        const double delta_y = from_point.y - to_point.y;
        return std::sqrt((delta_x * delta_x) + (delta_y * delta_y));
    }

    auto distance_to_segment(
            const Point& point, const Point& first, const Point& second)
            -> double {
        const double segment_x = second.x - first.x;
        const double segment_y = second.y - first.y;
        const double point_x = point.x - first.x;
        const double point_y = point.y - first.y;
        const double segment_squared =
                (segment_x * segment_x) + (segment_y * segment_y);
        if (segment_squared == 0.0) { return distance(point, first); }

        const double projection = ((point_x * segment_x) + (point_y * segment_y))
                / segment_squared;
        if (projection < 0.0) { return distance(point, first); }
        if (projection > 1.0) { return distance(point, second); }

        const Point projected{
                .x = first.x + (projection * segment_x),
                .y = first.y + (projection * segment_y)};
        return distance(point, projected);
    }

    auto is_inside(const Point& point, const Polygon& polygon) -> bool {
        if (polygon.points.empty()) { return false; }

        int crossing_count = 0;
        auto current = polygon.points.begin();
        Point previous = *current;
        ++current;

        for (; current != polygon.points.end(); ++current) {
            const Point& vertex = *current;
            if ((previous.y <= point.y && vertex.y > point.y)
                || (previous.y > point.y && vertex.y <= point.y)) {
                const double denominator = vertex.y - previous.y;
                if (denominator != 0.0) {
                    const double crossing_x = previous.x
                            + (((point.y - previous.y) / denominator)
                               * (vertex.x - previous.x));
                    if (point.x < crossing_x) { ++crossing_count; }
                }
            }
            previous = vertex;
        }

        const Point& closing_vertex = *polygon.points.begin();
        if ((previous.y <= point.y && closing_vertex.y > point.y)
            || (previous.y > point.y && closing_vertex.y <= point.y)) {
            const double denominator = closing_vertex.y - previous.y;
            if (denominator != 0.0) {
                const double crossing_x = previous.x
                        + (((point.y - previous.y) / denominator)
                           * (closing_vertex.x - previous.x));
                if (point.x < crossing_x) { ++crossing_count; }
            }
        }

        return crossing_count % 2 == 1;
    }

    auto distance_to_polygon(const Point& point, const Polygon& polygon)
            -> double {
        if (is_inside(point, polygon)) { return 0.0; }
        if (polygon.points.empty()) {
            return std::numeric_limits<double>::max();
        }

        double minimum_distance = std::numeric_limits<double>::max();
        auto current = polygon.points.begin();
        Point previous = *current;
        ++current;
        for (; current != polygon.points.end(); ++current) {
            minimum_distance = std::min(
                    minimum_distance,
                    distance_to_segment(point, previous, *current));
            previous = *current;
        }
        minimum_distance = std::min(
                minimum_distance,
                distance_to_segment(point, previous, *polygon.points.begin()));
        return minimum_distance;
    }

    auto closest_polygon_index(const Scene& scene, const Point& point)
            -> std::size_t {
        std::size_t closest_index = 0;
        double minimum_distance =
                distance_to_polygon(point, scene.polygons.at(closest_index));
        for (std::size_t index = 1; index < scene.polygons.size(); ++index) {
            const double candidate_distance =
                    distance_to_polygon(point, scene.polygons.at(index));
            if (candidate_distance < minimum_distance) {
                minimum_distance = candidate_distance;
                closest_index = index;
            }
        }
        return closest_index;
    }

    auto read_point(std::istringstream& input) -> Point {
        Point point;
        input >> point.x >> point.y;
        return point;
    }

    auto command_help() -> void {
        std::cout << "Commands:\n";
        std::cout << "A n x1 y1 ... xn yn - add polygon\n";
        std::cout << "D x1 y1 - delete closest polygon\n";
        std::cout << "a x1 y1 - add point to closest polygon\n";
        std::cout << "d x1 y1 - delete closest point\n";
        std::cout << "F x1 y1 - find closest polygon\n";
        std::cout << "f x1 y1 - find closest point\n";
        std::cout << "L n - list polygons with n vertices\n";
        std::cout << "L * - list all polygons\n";
        std::cout << "C n - list polygons with n vertices and vertices\n";
        std::cout << "C * - list all polygons and vertices\n";
        std::cout << "l - list all vertices\n";
        std::cout << "h - help\n";
        std::cout << "q - quit\n";
    }

    auto command_add_polygon(Scene& scene, std::istringstream& input) -> void {
        std::size_t vertex_count = 0;
        input >> vertex_count;
        Polygon polygon;
        for (std::size_t index = 0; index < vertex_count; ++index) {
            Point point;
            input >> point.x >> point.y;
            polygon.points.push_back(point);
        }
        scene.polygons.push_back(polygon);
    }

    auto command_delete_polygon(Scene& scene, std::istringstream& input) -> void {
        if (scene.polygons.empty()) {
            std::cout << "No polygons to delete.\n";
            return;
        }
        const Point point = read_point(input);
        const std::size_t closest_index = closest_polygon_index(scene, point);
        if (scene.polygons.size() == 1) {
            std::cout << "Warning: Deleting the only polygon.\n";
        }
        scene.polygons.erase(
                scene.polygons.begin()
                + static_cast<std::ptrdiff_t>(closest_index));
    }

    auto command_add_point(Scene& scene, std::istringstream& input) -> void {
        if (scene.polygons.empty()) {
            std::cout << "No polygons.\n";
            return;
        }
        const Point point = read_point(input);
        const std::size_t closest_index = closest_polygon_index(scene, point);
        scene.polygons.at(closest_index).points.push_back(point);
    }

    auto command_delete_point(Scene& scene, std::istringstream& input) -> void {
        const Point point = read_point(input);
        double minimum_distance = std::numeric_limits<double>::max();
        std::size_t polygon_index = 0;
        std::list<Point>::iterator point_iterator;
        bool found = false;

        for (std::size_t index = 0; index < scene.polygons.size(); ++index) {
            for (auto iterator = scene.polygons.at(index).points.begin();
                 iterator != scene.polygons.at(index).points.end();
                 ++iterator) {
                const double candidate_distance = distance(point, *iterator);
                if (candidate_distance < minimum_distance) {
                    minimum_distance = candidate_distance;
                    polygon_index = index;
                    point_iterator = iterator;
                    found = true;
                }
            }
        }

        if (!found) {
            std::cout << "No points.\n";
            return;
        }

        scene.polygons.at(polygon_index).points.erase(point_iterator);
        if (scene.polygons.at(polygon_index).points.size() < 3) {
            scene.polygons.erase(
                    scene.polygons.begin()
                    + static_cast<std::ptrdiff_t>(polygon_index));
        }
    }

    auto command_find_polygon(const Scene& scene, std::istringstream& input)
            -> void {
        if (scene.polygons.empty()) {
            std::cout << "No polygons.\n";
            return;
        }
        const Point point = read_point(input);
        const std::size_t closest_index = closest_polygon_index(scene, point);
        const double minimum_distance =
                distance_to_polygon(point, scene.polygons.at(closest_index));
        std::cout << "Closest polygon: " << closest_index << " at distance "
                  << minimum_distance << "\n";
    }

    auto command_find_point(const Scene& scene, std::istringstream& input)
            -> void {
        const Point point = read_point(input);
        double minimum_distance = std::numeric_limits<double>::max();
        Point closest_point{.x = 0.0, .y = 0.0};
        bool found = false;

        for (const Polygon& polygon : scene.polygons) {
            for (const Point& vertex : polygon.points) {
                const double candidate_distance = distance(point, vertex);
                if (candidate_distance < minimum_distance) {
                    minimum_distance = candidate_distance;
                    closest_point = vertex;
                    found = true;
                }
            }
        }

        if (!found) {
            std::cout << "No points.\n";
            return;
        }
        std::cout << "Closest point: (" << closest_point.x << ", "
                  << closest_point.y << ") at distance " << minimum_distance
                  << "\n";
    }

    auto parse_vertex_count(std::istringstream& input) -> std::size_t {
        std::string argument;
        input >> argument;
        if (argument.empty() || argument == "*") {
            return std::numeric_limits<std::size_t>::max();
        }
        try {
            const int count = std::stoi(argument);
            if (count < 0) { return std::numeric_limits<std::size_t>::max(); }
            return static_cast<std::size_t>(count);
        }
        catch (...) {
            return std::numeric_limits<std::size_t>::max();
        }
    }

    auto command_list_polygons(
            const Scene& scene, std::istringstream& input, bool with_vertices)
            -> void {
        const std::size_t requested_count = parse_vertex_count(input);
        const bool list_all =
                requested_count == std::numeric_limits<std::size_t>::max();

        for (std::size_t index = 0; index < scene.polygons.size(); ++index) {
            const Polygon& polygon = scene.polygons.at(index);
            if (!list_all && polygon.points.size() != requested_count) {
                continue;
            }
            if (with_vertices) {
                std::cout << "Polygon " << index << ":\n";
                for (const Point& vertex : polygon.points) {
                    std::cout << "  (" << vertex.x << ", " << vertex.y << ")\n";
                }
            }
            else {
                std::cout << "Polygon " << index << ": "
                          << polygon.points.size() << " vertices\n";
            }
        }
    }

    auto command_list_vertices(const Scene& scene) -> void {
        for (const Polygon& polygon : scene.polygons) {
            for (const Point& vertex : polygon.points) {
                std::cout << "(" << vertex.x << ", " << vertex.y << ")\n";
            }
        }
    }

    auto dispatch_command(
            Scene& scene, const std::string& command, std::istringstream& input)
            -> bool {
        if (command == "q") { return false; }
        if (command == "h") { command_help(); }
        else if (command == "A") { command_add_polygon(scene, input); }
        else if (command == "D") { command_delete_polygon(scene, input); }
        else if (command == "a") { command_add_point(scene, input); }
        else if (command == "d") { command_delete_point(scene, input); }
        else if (command == "F") { command_find_polygon(scene, input); }
        else if (command == "f") { command_find_point(scene, input); }
        else if (command == "L") { command_list_polygons(scene, input, false); }
        else if (command == "C") { command_list_polygons(scene, input, true); }
        else if (command == "l") { command_list_vertices(scene); }
        else { std::cout << "Invalid command. Type h for help.\n"; }
        return true;
    }

} // namespace

auto main() -> int {
    Scene scene;
    Polygon rectangle;
    rectangle.points = {
            {.x = 0.0, .y = 0.0},
            {.x = 100.0, .y = 0.0},
            {.x = 100.0, .y = 100.0},
            {.x = 0.0, .y = 100.0}};
    scene.polygons.push_back(rectangle);

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input{line};
        std::string command;
        input >> command;
        if (!dispatch_command(scene, command, input)) { break; }
    }
    return 0;
}
