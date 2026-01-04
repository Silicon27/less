# Strings

For fully compile time compatible strings, we require the compiler to be able to deduce individualistically that the string allows for compile time execution without any part of it being ambiguous. As the compile operates cautiously, any form of failure in compile time evaluation would cause runtime code generation.

One fundamental issue with `std::string` is that it is *dynamic*. This would be a prevalent issue throughout this project, as any dynamically allocated container suggests runtime code. We therefore use templates; although arcane, this approach is almost foolproof, allowing guaranteed compile time evaluation.

### Templates
For this we use Non-Type Template Parameters (NTTP) and packs. Unlike how you would normally go about it, in this approach, the base string struct looks something like this:
```c++
template <char... Cs>
struct string {
    static inline constexpr char value[sizeof...(Cs) + 1] = {Cs...};
    static consteval size_t max_idx() {return sizeof...(Cs) - 1;}
    static consteval size_t length() {return sizeof...(Cs);}
    static consteval const char* begin() {return value;}
    static consteval const char* end() {return value + sizeof...(Cs);}
};
```
If you were to go about making a string directly from this, it would be a type (otherwise the `consteval` members would fail), something like this:
```c++
using Str = string<'H', 'e', 'l', 'l', 'o'>
```
Due to `consteval`, any member for said string is invalid in runtime contexts:
```c++
size_t len = Str::length();     // invalid due to string::length() 
                                // being marked consteval
```
Of course this overcomplicates the process quite a bit, as you can see, you would have to specify the string character by character, not an easy process by today's means. 

We therefore create a helper to make strings for us instead. By using `std::index_sequence` we convert an array to a pack:
```c++
template <auto& Str, std::size_t N, std::size_t... Is>
consteval auto make_string_literal_helper(std::index_sequence<Is...>) {
    return string_literal<Str[Is]...>{};
}

template <auto& Str, std::size_t N>
struct make_string_literal {
    using type = decltype(make_string_literal_helper<Str, N>(std::make_index_sequence<N>{}));
};

template <auto& Str, std::size_t N>
using make_string_literal_t = typename make_string_literal<Str, N>::type;
```
Notice how we make use of `decltype`. Due to the nature of `consteval`, we would have to return a value, in this case, an instance of the type we just created (keep in mind all unique `string`s are individual types). We thereafter deduce the type of the instance, this also converts our value back to type form. 

Keep that trick in mind, as later on, it would be helpful in the making of subsequent helper functions. 

Now we attempt to implement concatenation. Here, it is in fact impossible to concatenate to the `string` type itself. As each distinct `string` is itself a whole new type, we would have to create a new type containing the value of the original `string` appended with the appending `string`. 

So, let's first create the signature of this helper:
```c++
template <typename Str1, typename Str2>
struct append;
```
Now, we specialize this signature for `char` packs
```c++
template <char... Cs1, char... Cs2>
struct append<string_literal<Cs1...>, string_literal<Cs2...>>
```
Now we need to remember an important concept: string literals contain a null (`\0`) at the end of them, meaning, to concatenate them, you would have to remove the `\0` from the end of the original string.

Therefore, the signature would look like this:
```c++
template <char... Cs1, char... Cs2>
struct append<string<Cs1...>, string<Cs2...>> {
    using str1 = remove_trailing_null_t<Cs1...>;
    using str2 = remove_trailing_null_t<Cs2...>;

    using type = decltype(
        []<char... C1, char... C2>(string<C1...>, string<C2...>) -> string<C1..., C2...>
        {return {};} (str1{}, str2{})
    );
};
```
To void you from the specifics, we only care about how `type` works. Here is where the magic happens, and how magic would happen for most of the other functions.

We define a lambda. The purpose of this lambda is that we are using the template argument deduction functionality. This allows us to extract the packs `str1` and `str2` hold (their respective `Cs`). 

How this works is straightforward once we break down the exotic syntax. The actual signature of the lambda is:  
```c++
[]<char... C1, char... C2>(string<C1...>, string<C2...>) -> string<C1..., C2...> {
    return {};
}
```

By calling this lambda immediately with `str1` and `str2` instances (`(str1{}, str2{})`) they get passed into the parameter slots, and from there, the compiler could simply deduce `Cs1` and `Cs2` for us.

We thereafter return an object of type `string<C1..., C2...>` (remember that both `C1` and `C2` have been stripped of their trailing nulls), and let `decltype` take the type and store it. 


