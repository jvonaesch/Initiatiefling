#ifndef CREATURE_LIST_HPP
#define CREATURE_LIST_HPP

#include <cstddef>
#include <string>
#include <vector>

class CreatureList {
public:
    struct Creature { std::string name; int initiative; };

    CreatureList() = default;
    ~CreatureList() = default;

    bool add(const std::string &name, int initiative);
    size_t size() const;
    bool empty() const;
    const Creature &at(size_t index) const;
    Creature &at(size_t index);
    size_t selectedIndex() const;
    void setSelection(size_t index);
    void moveSelection(int delta);
    std::vector<std::string> render() const;

private:
    bool shouldInsertBefore(const Creature &existing, const Creature &incoming) const;

    std::vector<Creature> items_;
    size_t selected_index_ = 0;
};

#endif
