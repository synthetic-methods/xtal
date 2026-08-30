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
\todo    Refactor `bundle`s like `cell`s to allow `bond::compose`.
*/
template <         class ...Us>	XTAL_TYP_(new) quantity;
template <         class ...Us>	XTAL_TYP_(let) quantity_t = typename quantity<Us...>::type;
template <class T, class ...Ks>	XTAL_TYP_(ask) quantity_q = bond::tagged_as_p<quantity_t, T    > and bond::tabbed_as_q<T, Ks...>;
template <class K, class ...Ts>	XTAL_TYP_(ask) quantity_p = bond::tagged_as_p<quantity_t, Ts...> and bond::tabbed_as_p<K, Ts...>;


////////////////////////////////////////////////////////////////////////////////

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
	,	bond::devise_vaporized_s<quantify, Us...>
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

		XTAL_VAL_(new,inline,implicit)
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
		XTAL_VAL_(new,inline,implicit)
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
