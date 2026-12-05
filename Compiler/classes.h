#pragma once
#include <variant>
#include <concepts>
#include <utility>
#include <memory>


template<class T, class... Ts>
auto reverse()
{
    if constexpr (sizeof...(Ts) == 0)
    {
        return std::type_identity<std::tuple<T>>{};
    }
    else
    {
        using R = typename decltype(reverse<Ts...>())::type;
        using Result = decltype(std::tuple_cat(
            std::declval<R>(),
            std::declval<std::tuple<T>>()
        ));

        return std::type_identity<Result>{};
    }
}

template<class... Ts>
using reverse_t = typename decltype(reverse<Ts...>())::type;


namespace std
{
    template<class... T> class TypeCollection {};

    template<typename TT> struct indirect
    {
    private:
        TT* m_ptr;

        explicit indirect(TT* ptr) : m_ptr(ptr)
        {

        }
    public:

        explicit operator bool() const
        {
            return m_ptr != nullptr;
        }
        
        TT* operator->()
        {
            return m_ptr;
        }
        TT& operator*()
        {
            return *m_ptr;
        }

        const TT& operator*() const
        {        
            return *m_ptr;
        }

        const TT* operator->() const
        {
            return m_ptr;
        }

        indirect(const indirect& other)
            : m_ptr(other ? new TT(*other) : nullptr)
        {
        }

        indirect(indirect&& other) noexcept
            : m_ptr(std::exchange(other.m_ptr, nullptr))
        {
        }

        indirect& operator=(const indirect& other)
        {
            if (this != &other)
            {
                indirect copy(other);
                std::swap(m_ptr, copy.m_ptr);
            }
            return *this;
        }
        indirect& operator=(indirect&& other) noexcept
        {
            if (this != &other)
            {
                delete m_ptr;
                m_ptr = std::exchange(other.m_ptr, nullptr);
            }
            return *this;
        }

        ~indirect()
        {
            delete m_ptr;
        }

        static indirect FromPtr(TT* ptr)
        {
            return indirect(ptr);
        }

        static indirect FromValue(const TT& value)
        {
            return indirect(new TT(value));
        }

        static indirect FromValue(TT&& value)
        { 
            return indirect(new TT(std::move(value)));
        }
    };

    template<typename... TT>
    struct OneOf : public std::variant<TT...>
    {
        using std::variant<TT...>::variant;

    public:

        template<class... Ts> requires (sizeof...(Ts) > 0)
        constexpr bool Is() const
        {
            return _is(this, std::type_identity<Ts>{}...);
        }

        template<class... Ts> requires (sizeof...(Ts) > 0)
        constexpr auto* As()
        {
            return _as<Ts...>(this);
        }

        template<class... Ts> requires (sizeof...(Ts) > 0)
        constexpr auto* As() const
        {
            return _as<Ts...>(this);
        }

        template<class Self, class Fn> constexpr decltype(auto) Invoke(this Self&& self, Fn&& fn)
        {
            return std::visit(std::forward<Fn>(fn),std::forward<Self>(self));
        }

    private:

        // Is: single alternative
        template<class T>
        static constexpr bool _is(const auto* p,std::type_identity<T>)
        {
            return std::get_if<T>(p) != nullptr;
        }

        // Is: collection of alternatives
        template<class... Ts>
        static constexpr bool _is(const auto* p,std::type_identity<std::TypeCollection<Ts...>>)
        {
            return ((std::get_if<Ts>(p) != nullptr) or ...);
        }

        // Is: recursive traversal
        template<class T, class... Ts> requires (sizeof...(Ts) > 0)
        static constexpr bool _is(const auto* p,std::type_identity<T>,std::type_identity<Ts>... ts)
        {
            return _is(std::get_if<T>(p), ts...);
        }

        // As: recursive traversal with automatic const propagation
        template<class T, class... Ts> static constexpr auto* _as(auto* p)
        {
            auto* pp = std::get_if<T>(p);

            if constexpr (sizeof...(Ts) == 0)
                return pp;
            else
                return _as<Ts...>(pp);
        }
    };
}

