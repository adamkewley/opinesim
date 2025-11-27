#include "IteratorRange.h"

#include <SimTKcommon/Testing.h>

#include <gtest/gtest.h>

#include <map>

using namespace SimTK;

TEST(IteratorRange, FirstLast)
{
    std::vector<int> v {1, 5, 6, 7, 9, 10, 15};

    {
        std::vector<int> indices {6, 7, 9};
        int index = 0;
        for (auto& x : makeIteratorRange(
                    std::lower_bound(v.begin(), v.end(), 6),
                    std::upper_bound(v.begin(), v.end(), 9))) {
            SimTK_TEST(indices[index] == x);
            index++;
        }
    }
}

TEST(IteratorRange, pair)
{
    std::multimap<std::string, int> map;
    map.insert({"avocado", 5});
    map.insert({"broccoli", 5});
    map.insert({"broccoli", 16});
    map.insert({"eggplant", 1});
    map.insert({"guineafowl", 11});
    map.insert({"broccoli", 17});
    map.insert({"broccoli", 5});
    map.insert({"avocado", 71});
    map.insert({"jackfruit", 8});

    {
        std::vector<int> avocado {5, 71};
        int index = 0;
        for (auto& x : makeIteratorRange(map.equal_range("avocado"))) {
            SimTK_TEST(avocado[index] == x.second);
            index++;
        }
    }

    {
        std::vector<int> broccoli {5, 16, 17, 5};
        int index = 0;
        for (auto& x : makeIteratorRange(map.equal_range("broccoli"))) {
            SimTK_TEST(broccoli[index] == x.second);
            index++;
        }
    }
}
