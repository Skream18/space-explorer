#pragma once
// =============================================================================
//  ObjectPool<T> - creates objects once and reuses them.
//
//  Creating and deleting objects while the game runs is slow and can cause
//  stutters. A pool makes them all up front; "spawning" just wakes up a
//  sleeping (inactive) one.
//
//  OOP idea: templates. The same code works for any T that has IsActive().
//  Because it stores std::unique_ptr<T>, a pool of a BASE class can also hold
//  different derived classes (polymorphism).
// =============================================================================

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

template <typename T>
class ObjectPool
{
public:
    void Add(std::unique_ptr<T> object) { m_objects.push_back(std::move(object)); }

    // Returns a sleeping object, or nullptr if all are busy. The search begins
    // at 'start' so that a mixed pool can hand out a random kind each time.
    T* Acquire(std::size_t start = 0)
    {
        for (std::size_t i = 0; i < m_objects.size(); ++i)
        {
            T& object = *m_objects[(start + i) % m_objects.size()];
            if (!object.IsActive())
            {
                return &object;
            }
        }
        return nullptr;
    }

    // Runs 'action' on every active object.
    template <typename Action>
    void ForEachActive(Action action)
    {
        for (auto& object : m_objects)
        {
            if (object->IsActive()) action(*object);
        }
    }

    template <typename Action>
    void ForEachActive(Action action) const
    {
        for (const auto& object : m_objects)
        {
            if (object->IsActive()) action(static_cast<const T&>(*object));
        }
    }

    std::size_t Size() const { return m_objects.size(); }

private:
    std::vector<std::unique_ptr<T>> m_objects;
};
