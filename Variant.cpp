#include <iostream>
#include <typeindex>
template<typename T0, typename... T1toN>
struct getMaxSize
{
    static constexpr std::size_t value1 = getMaxSize<T1toN...>::value;
    static constexpr std::size_t value2 = sizeof(T0);
    static constexpr std::size_t value = std::max(value1, value2);
};

template<typename T>
struct getMaxSize<T>
{
    static constexpr std::size_t value = sizeof(T);
};

static_assert(getMaxSize<int,float,double>::value == 8, "getMaxSize not working");

template<int INDEX,typename... Ts>
struct get_impl;

template<int INDEX, typename T0,typename... T1toN>
struct get_impl<INDEX,T0,T1toN...>:get_impl<INDEX-1,T1toN...>
{};

template<typename T0,typename... T1toN>
struct get_impl<0,T0,T1toN...>
{
    using type = T0;
};

template<typename T0,typename... T1toN>
struct getCount
{
    static constexpr int value = 1 + getCount<T1toN...>::value;
};

template<typename T>
struct getCount<T>
{
    static constexpr int value = 1;
};

template<typename... Ts>
class Variant
{
public:
    using FirstType = get_impl<0,Ts...>::type;
    Variant():
    m_curIndex(std::type_index(typeid(FirstType)))
    {
        new (m_buffer.data()) FirstType();
    }
    template<typename T>
    Variant& operator=(T&& val)
    {
        //destroy current Object 
        
        new (m_buffer.data()) T(std::forward<T>(val));
        m_curIndex = std::type_index(typeid(T));
        return *this;
    }

    template<typename T>
    T& get() const
    {
        using unQualified = std::remove_cvref_t<T>;
        if(m_curIndex != std::type_index(typeid(unQualified)))
        {
            throw std::bad_variant_access();
        }

        return *reinterpret_cast<unQualified*>(const_cast<std::byte*>(m_buffer.data()));
    }
    
    template<int INDEX = 0>
    int index_helper() const
    {
        using currentType = get_impl<INDEX,Ts...>::type;
        if(m_curIndex == std::type_index(typeid(currentType)))
        {
            return INDEX;
        }
        if constexpr (INDEX + 1 < totalCount)
        {
            return index_helper<INDEX+1>();
        }
        return -1;
    }

    template<typename T>
    bool holds_alternative()
    {
        return m_curIndex == std::type_index(typeid(T));
    }

    int index() const 
    {
        return index_helper();
    }

    private:
       static constexpr std::size_t reqSize = getMaxSize<Ts...>::value;
       static constexpr int totalCount = getCount<Ts...>::value;
       std::array<std::byte,reqSize> m_buffer;
       std::type_index  m_curIndex;


};

int main()
{
    auto maxSize = getMaxSize<int,float,double,char,long long int>::value;

    Variant<int,bool,double> myVariant;
    myVariant = 4;
    std::cout << "Index: " << myVariant.index() << " Value: " <<  myVariant.get<int>() << "\n";
    
    myVariant = 4.3;
    std::cout << "Index: " << myVariant.index() << " Value: " << myVariant.get<double>() << "\n";

    std::cout << "Holds Double: " << myVariant.holds_alternative<double>() << "\n";
}
