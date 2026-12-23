#ifndef COM_DESTRUCTIBLE_MANAGER_HPP
#define COM_DESTRUCTIBLE_MANAGER_HPP

#include <string>
#include <unordered_map>

namespace com {
template <typename T>
// TODO: properly document this
// Items need to have copy assignment constructors and destructors.
// TODO: I would eventually like to be able to emplace items instead of adding them.
class DestructibleManager {
  public:
    DestructibleManager() {};
    ~DestructibleManager() {};
    DestructibleManager(const DestructibleManager& other) = delete;
    DestructibleManager& operator=(const DestructibleManager& other) = delete;

    // Moves item into storage, do not use after.
    T* add_item(const std::string& name, T&& item) {
        T* slot = &items[name];
        *slot = std::move(item);
        return slot;
    }
    T* get_item(const std::string& name) { return &items.at(name); }
    void delete_item(const std::string& name) { items.erase(name); }
    bool contains(const std::string& name) { return items.contains(name); }

  private:
    std::unordered_map<std::string, T> items;
};

} // namespace com
#endif
