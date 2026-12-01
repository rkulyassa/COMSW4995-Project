#include <algorithm>
#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

struct Position {
    int x;
    int y;
};

enum class Direction { north, east, south, west };
constexpr std::array offsets{Position{0, -1}, Position{1, 0},
                             Position{0, 1}, Position{-1, 0}};

struct EntityState {
    Position position;
    Direction direction;
};

enum class Action { wait, move, turn };

struct Straight {
    Action operator()(bool blocked) const {
        return blocked ? Action::wait : Action::move;
    }
};

struct TurnWhenBlocked {
    Action operator()(bool blocked) const {
        return blocked ? Action::turn : Action::move;
    }
};

struct Dummy {
    Action operator()(bool) const { return Action::wait; }
};

struct Entity {
    int id;
    EntityState state;
    std::variant<Straight, TurnWhenBlocked, Dummy> rule;
};

class World {
public:
    World(int width, int height, std::vector<Entity> entities)
        : width_(width), height_(height), entities_(std::move(entities)) {
        if (width_ <= 0 || height_ <= 0) {
            throw std::invalid_argument("board dimensions must be positive");
        }
        std::ranges::sort(entities_, {}, &Entity::id);
        if (std::ranges::adjacent_find(entities_, {}, &Entity::id) != entities_.end()) {
            throw std::invalid_argument("entity IDs must be unique");
        }
        std::vector<bool> occupied(cell_count());
        for (const auto& entity : entities_) {
            const auto position = entity.state.position;
            if (!in_bounds(position) || occupied[cell_index(position)]) {
                throw std::invalid_argument("entities must start in distinct cells on the board");
            }
            occupied[cell_index(position)] = true;
        }
    }

    const std::vector<Entity>& entities() const { return entities_; }

    void step_forward() {
        std::vector<Cell> cells(cell_count(), Cell::empty);
        for (const auto& entity : entities_) {
            cells[cell_index(entity.state.position)] = Cell::occupied;
        }

        // Entities are sorted by ID, so the first claim on a free cell wins.
        for (auto& entity : entities_) {
            auto& state = entity.state;
            const auto heading = static_cast<std::size_t>(state.direction);
            const auto offset = offsets[heading];
            const Position target{state.position.x + offset.x, state.position.y + offset.y};
            // A claim does not change what the next entity sees as occupied at tick start.
            const bool blocked = !in_bounds(target) || cells[cell_index(target)] == Cell::occupied;
            const auto action = std::visit(
                [&](const auto& rule) { return rule(blocked); }, entity.rule);

            if (action == Action::turn) {
                state.direction = static_cast<Direction>((heading + 1) % offsets.size());
            } else if (action == Action::move && !blocked &&
                       cells[cell_index(target)] == Cell::empty) {
                cells[cell_index(target)] = Cell::claimed;
                state.position = target;
            }
        }
    }

private:
    enum class Cell { empty, occupied, claimed };

    bool in_bounds(Position p) const {
        return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
    }

    std::size_t cell_count() const { return static_cast<std::size_t>(width_) * height_; }
    std::size_t cell_index(Position p) const { return static_cast<std::size_t>(p.y) * width_ + p.x; }

    int width_;
    int height_;
    std::vector<Entity> entities_;
};

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: " << argv[0] << " [trace.sim]\n";
        return 1;
    }
    const char* trace_path = argc == 2 ? argv[1] : "trace.sim";

    using enum Direction;
    constexpr int width = 5;
    constexpr int height = 3;
    constexpr int ticks = 10;
    World world(width, height, {{1, {{0, 1}, east}, Straight{}},
                                {2, {{2, 1}, west}, TurnWhenBlocked{}},
                                {3, {{0, 0}, east}, Dummy{}}});

    std::ofstream output(trace_path);
    if (!output) {
        std::cerr << "Could not open trace file " << trace_path << '\n';
        return 1;
    }

    constexpr std::array directions{'N', 'E', 'S', 'W'};
    output << "{\n  \"version\": 2,\n  \"width\": " << width
           << ",\n  \"height\": " << height << ",\n  \"frames\": [\n";
    for (int tick = 0; tick <= ticks; ++tick) {
        if (tick > 0) {
            world.step_forward();
            output << ",\n";
        }
        output << "    {\"phase\": \"Forward\", \"tick\": " << tick << ", \"entities\": [";
        bool first_entity = true;
        for (const auto& [id, state, rule] : world.entities()) {
            const auto [x, y] = state.position;
            const char heading = directions[static_cast<std::size_t>(state.direction)];
            output << (first_entity ? "" : ", ") << "{\"id\": " << id << ", \"x\": " << x
                   << ", \"y\": " << y << ", \"heading\": \"" << heading << "\"}";
            first_entity = false;
        }
        output << "]}";
    }

    output << "\n  ]\n}\n";
    output.close();
    if (!output) {
        std::cerr << "Could not write trace to " << trace_path << '\n';
        return 1;
    }
}
