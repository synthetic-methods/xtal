#pragma once
#include "./any.hh"

#include "./fit.hh"




XTAL_ENV_(push)
namespace xtal::bond
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Provides an overloaded combination of `<Fs...>`,
conforming to `constant_q` if `applicable_q<Fs...>`.

\details
Defaults to `std::identity` for `<>`.

Facilitates `std::visit`ation via `operator()` when applied to `std::variant`s.
*/
////////////////////////////////////////////////////////////////////////////////

template <class... Fs>
struct operate : Fs...
{
	using type = operate;

	using Fs::operator()...;

	template <class ...Ts> XTAL_VAL_(inline,let) operator() (std::variant<Ts...>       &&v) noexcept -> decltype(auto) {return std::visit(XTAL_MOV_(v), *this);}
	template <class ...Ts> XTAL_VAL_(inline,let) operator() (std::variant<Ts...> const &&v) noexcept -> decltype(auto) {return std::visit(XTAL_MOV_(v), *this);}
	template <class ...Ts> XTAL_VAL_(inline,let) operator() (std::variant<Ts...>        &v) noexcept -> decltype(auto) {return std::visit(XTAL_REF_(v), *this);}
	template <class ...Ts> XTAL_VAL_(inline,let) operator() (std::variant<Ts...> const  &v) noexcept -> decltype(auto) {return std::visit(XTAL_REF_(v), *this);}

	template <constant_q T>
	XTAL_VAL_(return,inline,set)
	object()
	noexcept -> auto
	{
		return object<XTAL_ALL_(T{}())>();
	}
	template <variable_q T>
	XTAL_VAL_(return,inline,set)
	object()
	noexcept -> auto
	{
		using U = based_t<T>;
		XTAL_IF0
		XTAL_0IF_(to) (static_cast<U>(operate{}()))
		XTAL_0IF_(to)              (U(operate{}()))
		XTAL_0IF_(to)              (U{operate{}()})
	}

	template <constant_q T>
	XTAL_VAL_(return,inline,set)
	scalar(auto &&...oo)
	noexcept -> auto
	{
		return scalar<XTAL_ALL_(T{}())>(XTAL_REF_(oo)...);
	}
	template <inapplicable_q T, variable_q U=T> requires un_v<based_q<T, U>>
	XTAL_VAL_(return,inline,set)
	scalar(auto &&...oo)
	noexcept -> auto
	{
		return scalar<based_t<T>, based_t<U>>(XTAL_REF_(oo)...);
	}
	/*!
	\brief   Reproduces the constant at the required resolution.
	*/
	template <inapplicable_q T, variable_q U=T> requires in_v<based_q<T, U>>
	XTAL_VAL_(return,inline,set)
	scalar(auto &&o)
	noexcept -> auto
	{
		using _U = typename fluid<U>::value_type;
		XTAL_IF0
		XTAL_0IF                (same_q<U, _U>) {return U(XTAL_REF_(o));}
		XTAL_0IF             (incomplete_q<_U>) {return U(XTAL_REF_(o));}
		XTAL_0IF_(else)                         {return U(scalar<T, _U>(XTAL_REF_(o)));}
	}
	/*!
	\brief   Reduces the type resolution such that it can be applied as a scalar.
	*/
	template <inapplicable_q T, variable_q U=T>requires in_v<based_q<T, U>>
	XTAL_VAL_(return,inline,set)
	scalar()
	noexcept -> auto
	{
		using _U = typename fluid<U>::value_type;
		XTAL_IF0
		XTAL_0IF                (same_q<U, _U>) {return object<    U>();}
		XTAL_0IF             (incomplete_q<_U>) {return object<    U>();}
		XTAL_0IF (requires (T t, U u) {t | u;}) {return scalar<T, _U>();}
		XTAL_0IF (requires (T t, U u) {t + u;}) {return scalar<T, _U>();}
		XTAL_0IF (requires (T t, U u) {t & u;}) {return scalar<T, _U>();}
		XTAL_0IF (requires (T t, U u) {t * u;}) {return scalar<T, _U>();}
		XTAL_0IF_(else)                         {return object<    U>();}
	//	TODO: Make operational requirements explicit.
	}


	template <constant_q T>
	XTAL_VAL_(return,inline,set)
	versor(auto &&...oo)
	noexcept -> auto
	{
		return versor<XTAL_ALL_(T{}())>(XTAL_REF_(oo)...);
	}
	template <inapplicable_q T, variable_q U=T> requires un_v<based_q<T, U>>
	XTAL_VAL_(return,inline,set)
	versor(auto &&...oo)
	noexcept -> auto
	{
		return versor<based_t<T>, based_t<U>>(XTAL_REF_(oo)...);
	}
	/*!
	\brief   Reduces the type resolution and provides the reciprocal.
	*/
	template <inapplicable_q T, variable_q U=T> requires in_v<based_q<T, U>>
	XTAL_VAL_(return,inline,set)
	versor()
	noexcept -> auto
	{
		static_assert(not std::is_pointer_v<T>);
		using _U = typename fluid<U>::value_type;
		auto constexpr _U_1 = scalar<T, _U>(1.f);
		auto constexpr  U_1 = scalar<T,  U>(1.f);
		auto constexpr  U_o = scalar<T,  U>();
		auto constexpr  T_o = object<T    >();
		auto constexpr  V_o = operate<decltype([] XTAL_1FN_(to) (U_1/U_o))>{};
		XTAL_IF0
		XTAL_0IF                (same_q<U, _U>) {return V_o;}
		XTAL_0IF             (incomplete_q<_U>) {return V_o;}
		XTAL_0IF         (requires {_U_1/T_o;}) {return versor<T, _U>();}
		XTAL_0IF_(else)                         {return V_o;}
	}


	template <class T>
	XTAL_VAL_(return,inline,implicit)
	operator T() const
	noexcept {return object<T>();}

	XTAL_VAL_(return,inline,met) operator + (operate const &t)
	noexcept -> auto
	{
		auto constexpr value = operate{}();
		using value_type = decltype(value);
		XTAL_IF0
		XTAL_0IF (un_v<integral_q<value_type>>) return operate<decltype([] XTAL_1FN_(to) (+                 value ))>{};
		XTAL_0IF (in_v<integral_q<value_type>>) return operate<decltype([] XTAL_1FN_(to) (+xtd::signed_cast(value)))>{};
	}
	XTAL_VAL_(return,inline,met) operator - (operate const &t)
	noexcept -> auto
	{
		auto constexpr value = operate{}();
		using value_type = decltype(value);
		XTAL_IF0
		XTAL_0IF (un_v<integral_q<value_type>>) return operate<decltype([] XTAL_1FN_(to) (-                 value ))>{};
		XTAL_0IF (in_v<integral_q<value_type>>) return operate<decltype([] XTAL_1FN_(to) (-xtd::signed_cast(value)))>{};
	}
	XTAL_VAL_(return,inline,met) operator ~ (operate const &t)
	noexcept -> auto
	{
		auto constexpr value = operate{}();
		using value_type = decltype(value);
		return operate<decltype([] XTAL_1FN_(to) (~value))>{};
	}

	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator <=> (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (object<T>() <=> t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  == (same_q<operate> auto const &, T const &t) noexcept -> bool   requires XTAL_TRY_(to) (object<T>()  == t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator <=> (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t <=> object<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  == (T const &t, same_q<operate> auto const &) noexcept -> bool   requires XTAL_TRY_(to) (t  == object<T>())

	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  -  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (scalar<T>()  -  t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  +  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (scalar<T>()  +  t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  *  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (scalar<T>()  *  t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  /  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (scalar<T>()  /  t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  %  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (scalar<T>()  %  t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  &  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (scalar<T>()  &  t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  ^  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (scalar<T>()  ^  t)
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  |  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (scalar<T>()  |  t)

	template <    constant_q T> XTAL_VAL_(return,inline,met) operator  -  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (operate<decltype([] XTAL_1FN_(to) (operate{}() - T{}()))>{})
	template <    constant_q T> XTAL_VAL_(return,inline,met) operator  +  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (operate<decltype([] XTAL_1FN_(to) (operate{}() + T{}()))>{})
	template <    constant_q T> XTAL_VAL_(return,inline,met) operator  *  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (operate<decltype([] XTAL_1FN_(to) (operate{}() * T{}()))>{})
	template <    constant_q T> XTAL_VAL_(return,inline,met) operator  /  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (operate<decltype([] XTAL_1FN_(to) (operate{}() / T{}()))>{})
	template <    constant_q T> XTAL_VAL_(return,inline,met) operator  %  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (operate<decltype([] XTAL_1FN_(to) (operate{}() % T{}()))>{})
	template <    constant_q T> XTAL_VAL_(return,inline,met) operator  &  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (operate<decltype([] XTAL_1FN_(to) (operate{}() & T{}()))>{})
	template <    constant_q T> XTAL_VAL_(return,inline,met) operator  ^  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (operate<decltype([] XTAL_1FN_(to) (operate{}() ^ T{}()))>{})
	template <    constant_q T> XTAL_VAL_(return,inline,met) operator  |  (same_q<operate> auto const &, T const &t) noexcept -> auto   requires XTAL_TRY_(to) (operate<decltype([] XTAL_1FN_(to) (operate{}() | T{}()))>{})

	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  -  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t  -  scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  +  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t  +  scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  *  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t  *  scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  /  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t  *  versor<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  %  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t  %  scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  &  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t  &  scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  ^  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t  ^  scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator  |  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t  |  scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator >>  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t >>  scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(return,inline,met) operator <<  (T const &t, same_q<operate> auto const &) noexcept -> auto   requires XTAL_TRY_(to) (t <<  scalar<T>())

	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator  -= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t  -= scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator  += (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t  += scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator  *= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t  *= scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator  /= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t  *= versor<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator  %= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t  %= scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator  &= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t  &= scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator  ^= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t  ^= scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator  |= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t  |= scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator <<= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t <<= scalar<T>())
	template <inapplicable_p T> XTAL_VAL_(mutate,inline,met) operator >>= (T       &t, same_q<operate> auto const &) noexcept -> auto & requires XTAL_TRY_(to) (t >>= scalar<T>())

};
template <inapplicable_q T>
struct operate<T> : operate<decltype([] (auto &&...oo)
XTAL_0FN -> decltype(auto)
{
	XTAL_IF0
	XTAL_0IF_(to) (T   {XTAL_REF_(oo)...})
	XTAL_0IF_(to) (T   (XTAL_REF_(oo)...))
	XTAL_0IF_(to) (T{} (XTAL_REF_(oo)...))
})>
{
};
template <>
struct operate<> : std::identity
{
};


template <class ...Fs>
operate(Fs...) -> operate<Fs...>;


////////////////////////////////////////////////////////////////////////////////

/*!
\returns	The bit-shifted result if `integral_q<T>`,
otherwise fractional mutiplication by `exp2(t)`.
*/
template <inapplicable_p T, class ...Fs>
XTAL_VAL_(return,inline,let)
operator << (operate<Fs...> const &, T const &t)
noexcept -> decltype(auto)
{
	auto o = operate<Fs...>::template object<T>();
	if constexpr (integral_variable_q<T, decltype(o)>)  {
		if (t < T{}) {o >>= -t;}
		else         {o <<=  t;}
	}
	else {
		o *= fit<T>::diplo_f(t);
	}
	return o;
}
/*!
\returns	The bit-shifted result if `integral_q<T>`,
otherwise fractional division by `exp2(t)`.
*/
template <inapplicable_p T, class ...Fs>
XTAL_VAL_(return,inline,let)
operator >> (operate<Fs...> const &, T const &t)
noexcept -> decltype(auto)
{
	auto o = operate<Fs...>::template object<T>();
	if constexpr (integral_variable_q<T, decltype(o)>)  {
		if (t < T{}) {o <<= -t;}
		else         {o >>=  t;}
	}
	else {
		o *= fit<T>::haplo_f(t);
	}
	return o;
}


namespace _detail
{///////////////////////////////////////////////////////////////////////////////

template <auto o>
auto constexpr operate_v = [] XTAL_1FN -> auto {
	XTAL_IF0
	XTAL_0IF (  applicable_q<decltype(o)>) {return                  (o);}
	XTAL_0IF (inapplicable_q<decltype(o)>) {return [] XTAL_1FN_(to) (o);}
}();


}///////////////////////////////////////////////////////////////////////////////

template <auto ...oo>
auto constexpr operate_v = operate{_detail::operate_v<oo>...};

template <auto ...oo>
using operate_t = decltype(operate_v<oo...>);


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
