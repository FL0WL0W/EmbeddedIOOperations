#pragma once

#include <cstdint>
#include <memory>
#include <new>
#include <utility>
#include <vector>

namespace EmbeddedIOOperations
{
    class ServiceRegistry
    {
        // A distinct address for each interface, including on builds without RTTI.
        template<class T> inline static uint8_t TypeKey;

        struct Entry
        {
            uint32_t Id;
            const void *Type;
            void *Service;
            void (*Destroy)(void *);
        };

        std::vector<Entry> _entries;
        size_t _platformCount = 0;

    public:
        ServiceRegistry() = default;
        ServiceRegistry(const ServiceRegistry &) = delete;
        ServiceRegistry &operator=(const ServiceRegistry &) = delete;
        ~ServiceRegistry() { ClearTune(); }

        template<class T>
        T *TryGet(uint32_t id) const
        {
            for (const auto &entry : _entries)
                if (entry.Id == id && entry.Type == &TypeKey<T>)
                    return static_cast<T *>(entry.Service);
            return nullptr;
        }

        // Borrowed services stay with their provider, including cached ISO-TP channels.
        template<class T>
        bool Register(uint32_t id, T *service)
        {
            if (!service || TryGet<T>(id)) return false;
            _entries.push_back({id, &TypeKey<T>, service, nullptr});
            return true;
        }

        // The board publishes its services before any tune instructions run.
        template<class T>
        bool RegisterPlatform(uint32_t id, T *service)
        {
            if (_entries.size() != _platformCount || !Register<T>(id, service)) return false;
            ++_platformCount;
            return true;
        }

        template<class T, class Visit>
        void ForEachPlatform(Visit visit) const
        {
            for (size_t i = 0; i < _platformCount; ++i)
                if (_entries[i].Type == &TypeKey<T>) visit(_entries[i].Id);
        }

        template<class T, class... Args>
        bool Create(uint32_t id, Args &&...args)
        {
            if (TryGet<T>(id)) return false;
            std::unique_ptr<T> service(new (std::nothrow) T(std::forward<Args>(args)...));
            if (!service) return false;
            _entries.push_back({id, &TypeKey<T>, service.get(),
                                [](void *value) { delete static_cast<T *>(value); }});
            service.release();
            return true;
        }

        void ClearTune()
        {
            while (_entries.size() > _platformCount)
            {
                const auto entry = _entries.back();
                _entries.pop_back();
                if (entry.Destroy) entry.Destroy(entry.Service);
            }
        }
    };
}
