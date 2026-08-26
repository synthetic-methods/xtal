#pragma once
#include "./any.hh"
#include "./quantify.hh"





XTAL_ENV_(push)
namespace xtal::atom
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

/*!
\brief   Extends `quantify` with component-wise operation.
\detail  Resolves as `*_group` based on the supplied operator.
\todo    Refactor `bucket`s like `cell`s to allow `bond::compose`.
*/
template <         class ...Us>	XTAL_TYP_(new) quantity;
template <         class ...Us>	XTAL_TYP_(let) quantity_t = typename quantity<Us...>::type;
template <class T, class ...Ks>	XTAL_TYP_(ask) quantity_q = bond::tagged_as_p<quantity_t, T    > and bond::tabbed_as_q<T, Ks...>;
template <class K, class ...Ts>	XTAL_TYP_(ask) quantity_p = bond::tagged_as_p<quantity_t, Ts...> and bond::tabbed_as_p<K, Ts...>;

namespace _detail
{///////////////////////////////////////////////////////////////////////////////

template <         class ...Us> struct quantum    : bond::compose<quantum<Us>...> {};
template <class U             > struct quantum<U> : bond::compose<              > {};

template <>
struct quantum<xtd::plus<>>
{
	template <class S>
	class subtype : public S
	{
		using S_ = S;
		using A_ = typename S_:: archetype;
		using T_ = typename S_:: self_type;
		using U_ = typename S_::value_type;

	public:// CONSTRUCT
		using S_::S_;

	public:// OPERATE
		using S_::self;
		using S_::operator+; using S_::operator+=;
		using S_::operator-; using S_::operator-=;

		XTAL_VAL_(return,inline,get) operator + (bond::tab_preference_p<T_> auto const &w) const noexcept requires quantity_q<decltype(w)> {return    w + self();}
		XTAL_VAL_(return,inline,get) operator + (bond::tab_precedence_q<T_> auto const &w) const noexcept requires quantity_q<decltype(w)> {return    S_::add2_(w);}
		XTAL_VAL_(return,inline,get) operator - (bond::tab_precedence_q<T_> auto const &w) const noexcept requires quantity_q<decltype(w)> {return    S_::sub2_(w);}
		XTAL_VAL_(mutate,inline,get) operator +=(bond::tab_precedence_q<T_> auto const &w)       noexcept requires quantity_q<decltype(w)> {return    S_::add1_(w);}
		XTAL_VAL_(mutate,inline,get) operator -=(bond::tab_precedence_q<T_> auto const &w)       noexcept requires quantity_q<decltype(w)> {return    S_::sub1_(w);}
		XTAL_VAL_(mutate,inline,get) operator +=(std ::initializer_list<U_>             w)       noexcept requires fixed_valued_q<A_>      {return self() += T_(w);}
		XTAL_VAL_(mutate,inline,get) operator -=(std ::initializer_list<U_>             w)       noexcept requires fixed_valued_q<A_>      {return self() -= T_(w);}
		/*!
		\returns	The reduction of `self` w.r.t. multiplication.
		*/
		XTAL_VAL_(return,inline,let)
		crush() const
		noexcept -> auto
		{
			return S_::template reduce<xtd::plus<>{}>();
		}

	};
};
template <>
struct quantum<xtd::multiplies<>>
{
	template <class S>
	class subtype : public S
	{
		using S_ = S;
		using A_ = typename S_:: archetype;
		using T_ = typename S_:: self_type;
		using U_ = typename S_::value_type;

	public:// CONSTRUCT
		using S_::S_;

	public:// OPERATE
		using S_::self;
		using S_::operator*; using S_::operator*=;
		using S_::operator/; using S_::operator/=;

		XTAL_VAL_(return,inline,get) operator * (bond::tab_preference_p<T_> auto const &w) const noexcept requires quantity_q<decltype(w)> {return    w * self();}
		XTAL_VAL_(return,inline,get) operator * (bond::tab_precedence_q<T_> auto const &w) const noexcept requires quantity_q<decltype(w)> {return    S_::mul2_(w);}
		XTAL_VAL_(return,inline,get) operator / (bond::tab_precedence_q<T_> auto const &w) const noexcept requires quantity_q<decltype(w)> {return    S_::div2_(w);}
		XTAL_VAL_(mutate,inline,get) operator *=(bond::tab_precedence_q<T_> auto const &w)       noexcept requires quantity_q<decltype(w)> {return    S_::mul1_(w);}
		XTAL_VAL_(mutate,inline,get) operator /=(bond::tab_precedence_q<T_> auto const &w)       noexcept requires quantity_q<decltype(w)> {return    S_::div1_(w);}
		XTAL_VAL_(mutate,inline,get) operator *=(std ::initializer_list<U_>             w)       noexcept requires fixed_valued_q<A_>      {return self() *= T_(w);}
		XTAL_VAL_(mutate,inline,get) operator /=(std ::initializer_list<U_>             w)       noexcept requires fixed_valued_q<A_>      {return self() /= T_(w);}
		/*!
		\returns	The reduction of `self` w.r.t. multiplication.
		*/
		XTAL_VAL_(return,inline,let)
		crush() const
		noexcept -> auto
		{
			return S_::template reduce<xtd::multiplies<>{}>();
		}

	};
};
/*/// Already expanded!
template <>
struct quantum<xtd::plus_multiplies<>>
:	bond::compose<quantum<xtd::plus<>>, quantum<xtd::multiplies<>>>
{};
/***/


}///////////////////////////////////////////////////////////////////////////////

template <class ...Us> requires un_v<bond::devise_condensed_p<          Us...>>
struct quantity<Us ...> :            bond::devise_condensed_s<quantity, Us...>
{};
template <class ...Us>
struct quantity
{
private:
	template <class T>
	using endotype = typename quantify<Us...>::template homotype<T>;

	template <class T>
	using holotype = bond::compose_s<endotype<T>
	,	bond::tag<quantity_t>
	,	_detail::quantum<Us...>
	>;

public:
	template <class T>
	class homotype : public holotype<T>
	{
		using S_ = holotype<T>;

	public:// CONSTRUCT
		using S_::S_;

	};
	template <class T>
	requires in_q<std::     multiplies <>, Us...>
	and      un_q<std::plus            <>, Us...>
	and      un_q<xtd::plus_multiplies <>, Us...>
	class homotype<T> : public holotype<T>
	{
		using S_ = holotype<T>;
		using A_ = typename S_:: archetype;
		using U_ = typename S_::value_type;

	public:// OPERATE
		using S_::self;
		using S_::size;

	public:// CONSTRUCT
	//	using S_::S_;

		XTAL_VAL_(delete) (homotype, noexcept=default)
		XTAL_VAL_(create) (homotype, noexcept=default)
		XTAL_VAL_(move)   (homotype, noexcept=default)
		XTAL_VAL_(copy)   (homotype, noexcept=default)
		XTAL_VAL_(induce) (homotype, noexcept,homotype)
		XTAL_VAL_(reduce) (homotype, noexcept,S_)

		XTAL_VAL_(new,implicit)
		homotype()
		noexcept
		requires un_v<0, size> and fixed_valued_q<A_>
		{
			_detail::initialize_with(S_::begin(), size(), U_{one});
		}
		/*!
		\brief  	Constructs the constant `quantity` using the `std::initializer_list` provided.
		If `1 == w.size()`, the provided value is repeated.
		*/
		XTAL_VAL_(new,implicit)
		homotype(std::initializer_list<U_> xs)
		noexcept
		requires un_v<0, size> and fixed_valued_q<A_>
		{
			auto const sN = xs.   size(); assert(sN <= size);
			auto       x0 = xs.  begin();
			auto       y0 = S_:: begin();
			_detail::move_to(y0, x0, sN);
			if (1 == sN) {_detail::initialize_with(std::next(y0, sN), size() - sN, S_::front());}
		}

	};
	using type = bond::derive_t<homotype>;

};


////////////////////////////////////////////////////////////////////////////////
/**/
template <class ...Us> requires bond::devise_condensed_p<Us...>
and in_q<xtd::plus            <>, Us...>
and in_q<xtd::     multiplies <>, Us...>
and un_q<xtd::plus_multiplies <>, Us...>
struct 	quantity<Us...>
:	    	quantity<Us...,
				        xtd::plus_multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and un_q<xtd::plus            <>, Us...>
and un_q<xtd::     multiplies <>, Us...>
and in_q<xtd::plus_multiplies <>, Us...>
struct	quantity<Us...>
:			quantity<Us...,
				xtd::plus<>, xtd::multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and in_q<xtd::plus            <>, Us...>
and un_q<xtd::     multiplies <>, Us...>
and in_q<xtd::plus_multiplies <>, Us...>
struct	quantity<Us...>
:			quantity<Us...,
				             xtd::multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and un_q<xtd::plus            <>, Us...>
and in_q<xtd::     multiplies <>, Us...>
and in_q<xtd::plus_multiplies <>, Us...>
struct	quantity<Us...>
:			quantity<Us...,
				xtd::plus<>>
{};
/***/
/**/
template <class ...Us> requires bond::devise_condensed_p<Us...>
and                  (...and un_v<xtd::named_operation<Us>>)
and in_v<bond::tabbed_as_p<                  xtd::plus           <>, unstruct_t<Us>...>>
and in_v<bond::tabbed_as_p<                  xtd::     multiplies<>, unstruct_t<Us>...>>
or  in_v<bond::tabbed_as_p<                  xtd::plus_multiplies<>, unstruct_t<Us>...>>
struct 	quantity<Us...>
:	    	quantity<Us...,
				        xtd::plus_multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and                  (...and un_v<xtd::named_operation<Us>>)
and un_v<bond::tabbed_as_p<                  xtd::plus           <>, unstruct_t<Us>...>>
and in_v<bond::tabbed_as_p<                  xtd::     multiplies<>, unstruct_t<Us>...>>
and un_v<bond::tabbed_as_p<                  xtd::plus_multiplies<>, unstruct_t<Us>...>>
struct	quantity<Us...>
:			quantity<Us...,
				             xtd::multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and                  (...and un_v<xtd::named_operation<Us>>)
and in_v<bond::tabbed_as_p<                  xtd::plus           <>, unstruct_t<Us>...>>
and un_v<bond::tabbed_as_p<                  xtd::     multiplies<>, unstruct_t<Us>...>>
and un_v<bond::tabbed_as_p<                  xtd::plus_multiplies<>, unstruct_t<Us>...>>
struct	quantity<Us...>
:			quantity<Us...,
				xtd::plus<>>
{};

/***/
////////////////////////////////////////////////////////////////////////////////

template <class ...Us>
XTAL_VAL_(let) quantity_f = [] XTAL_1FN_(call) (_detail::factory<quantity_t, Us...>::make);


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
