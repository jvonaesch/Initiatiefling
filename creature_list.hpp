#ifndef CREATURE_LIST_HPP
#define CREATURE_LIST_HPP

#include <string>
#include <vector>

class CreatureList {
public:
    struct Creature { std::string name; int initiative; };

    CreatureList() = default;
    ~CreatureList() = default;

    bool add(const std::string &name, int initiative);
    void moveSelection(int delta);
    std::vector<std::string> render() const;

private:
    bool shouldInsertBefore(const Creature &existing, const Creature &incoming) const;

    std::vector<Creature> items_;
    size_t selected_index_ = 0;
};

#endif
