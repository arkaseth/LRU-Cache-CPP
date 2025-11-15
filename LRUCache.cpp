#include <iostream>
#include <memory>
#include <list>
#include <unordered_map>
#include <algorithm>

template <typename T>
class LRUCache
{
    int capacity;
    std::list<std::pair<int, T>> items;
    std::unordered_map<int, typename std::list<std::pair<int, T>>::iterator> map;

public:
    explicit LRUCache(int cap) : capacity(cap) {}
    ~LRUCache() = default;

    T *get(int key)
    {
        auto it = map.find(key);

        if (it != map.end())
        {
            items.splice(items.begin(), items, it->second);
            return std::addressof(it->second->second);
        }
        else
        {
            return nullptr;
        }
    }

    void put(int key, T value)
    {
        auto it = map.find(key);

        if (it != map.end())
        {
            it->second->second = value;
            items.splice(items.begin(), items, it->second);
        }
        else
        {
            if (items.size() == capacity)
            {
                auto lru = items.back();
                map.erase(lru.first);
                items.pop_back();
            }
            items.emplace_front(key, value);
            map[key] = items.begin();
        }
    }
};

int main()
{
    LRUCache<std::string> *cache = new LRUCache<std::string>(2);
    // LRUCache<std::string> cache(2);

    cache->put(1, "Hello");
    cache->put(2, "World");

    std::string *str = cache->get(2);
    if (str)
        std::cout << "Value for key 2 is " << *str << std::endl;
    else
        std::cout << "Value for key 2 not found" << std::endl;

    cache->put(3, "Foo");
    str = cache->get(1);
    if (str)
        std::cout << "Value for key 1 is " << *str << std::endl;
    else
        std::cout << "Value for key 1 not found" << std::endl;

    str = cache->get(3);
    if (str)
        std::cout << "Value for key 3 is " << *str << std::endl;
    else
        std::cout << "Value for key 3 not found" << std::endl;

    return 0;
}