#pragma once
#include "./any.hh"
#include "./quantity.hh"





XTAL_ENV_(push)
namespace xtal::atom
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Extends `quantity` with component-wise addition and differential succession.
*/
template <         class ...Us>	XTAL_TYP_(new) differential;
template <         class ...Us>	XTAL_TYP_(let) differential_t = typename differential<Us...>::type;
template <class T, class ...Ks>	XTAL_TYP_(ask) differential_q = bond::tagged_as_p<differential_t, T    > and bond::tabbed_as_q<T, Ks...>;
template <class K, class ...Ts>	XTAL_TYP_(ask) differential_p = bond::tagged_as_p<differential_t, Ts...> and bond::tabbed_as_p<K, Ts...>;


////////////////////////////////////////////////////////////////////////////////

template <class ...Us> requires un_v<bond::devise_condensed_p<              Us...>>
struct differential<Us...> :         bond::devise_condensed_s<differential, Us...>
{};
template <class ...Us>
struct differential
{
	template <class T>
	using endotype = typename quantity<Us...>::template homotype<T>;

	template <class T>
	using holotype = bond::compose_s<endotype<T>
	,	bond::tag<differential_t>
	>;
	template <class T>
	class homotype : public holotype<T>
	{
		using S_ = holotype<T>;
		using A_ = typename S_:: archetype;

	public:// CONSTRUCT
		using S_::S_;
		using V_ = typename S_::scale_type;
		using U_ = typename S_::value_type;

		using typename S_::value_type;
		using typename S_::scale_type;

	public:// ACCESS
		using S_::size;
		using S_::self;
		using S_::twin;

		template <int N_del>
		XTAL_VAL_(inline,let)
		grade(auto &&x)
		noexcept -> T &
		requires in_v<2, size>
		{
			auto  &s   = self();
			get<1>(s)  = XTAL_REF_(x) - get<0>(s);
			get<1>(s) *= bond::fit<V_>::ratio_f(1, N_del);
			return s;
		}
		template <int N_del>
		XTAL_VAL_(inline,let)
		graded(auto &&x)
		noexcept -> T
		requires in_v<2, size>
		{
			return twin().grade(XTAL_REF_(x));
		}

	public:// OPERATE

		XTAL_VAL_(inline,let) operator++(int)
		noexcept -> auto {auto t = twin(); operator++(); return t;}

		XTAL_VAL_(inline,let) operator--(int)
		noexcept -> auto {auto t = twin(); operator--(); return t;}

		/*!
		\brief  	Produces the successor by pairwise addition from `begin()` to `end()`,
		assuming the entries of `this` are finite differences/derivatives.
		*/
		XTAL_VAL_(inline,let)
		operator ++ ()
		noexcept -> T &
		{
			bond::seek_to_e<(int) size - 1>([this]<constant_q I> (I)
			XTAL_0FN -> void {
				XTAL_IF0
				XTAL_0IF (in_q<xtd::       plus<>, Us...>) {
					S_::template element<0 + I{}>() += S_::template element<1 + I{}>();
				}
				XTAL_0IF (in_q<xtd:: multiplies<>, Us...>) {
					S_::template element<0 + I{}>() *= S_::template element<1 + I{}>();
				}
			});
			return self();
		}
		/*!
		\brief  	Produces the predecessor by pairwise subtraction from `end()` to `begin()`,
		assuming the entries of `this` are finite differences/derivatives.
		*/
		XTAL_VAL_(inline,let)
		operator -- ()
		noexcept -> T &
		{
			bond::seek_to_e<1 - (int) size>([this]<constant_q I> (I)
			XTAL_0FN -> void {
				XTAL_IF0
				XTAL_0IF (in_q<xtd::       plus<>, Us...>) {
					S_::template element<0 + I{}>() -= S_::template element<1 + I{}>();
				}
				XTAL_0IF (in_q<xtd:: multiplies<>, Us...>) {
					S_::template element<0 + I{}>() /= S_::template element<1 + I{}>();
				}
			});
			return self();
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
struct 	differential<Us...>
:	    	differential<Us...,
				        xtd::plus_multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and un_q<xtd::plus            <>, Us...>
and un_q<xtd::     multiplies <>, Us...>
and in_q<xtd::plus_multiplies <>, Us...>
struct	differential<Us...>
:			differential<Us...,
				xtd::plus<>, xtd::multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and in_q<xtd::plus            <>, Us...>
and un_q<xtd::     multiplies <>, Us...>
and in_q<xtd::plus_multiplies <>, Us...>
struct	differential<Us...>
:			differential<Us...,
				             xtd::multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and un_q<xtd::plus            <>, Us...>
and in_q<xtd::     multiplies <>, Us...>
and in_q<xtd::plus_multiplies <>, Us...>
struct	differential<Us...>
:			differential<Us...,
				xtd::plus<>>
{};
/***/
/**/
template <class ...Us> requires bond::devise_condensed_p<Us...>
and                  (...and un_v<xtd::named_operation<Us>>)
and in_v<bond::tabbed_as_p<                  xtd::plus           <>, unstruct_t<Us>...>>
and in_v<bond::tabbed_as_p<                  xtd::     multiplies<>, unstruct_t<Us>...>>
or  in_v<bond::tabbed_as_p<                  xtd::plus_multiplies<>, unstruct_t<Us>...>>
struct 	differential<Us...>
:	    	differential<Us...,
				        xtd::plus_multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and                  (...and un_v<xtd::named_operation<Us>>)
and un_v<bond::tabbed_as_p<                  xtd::plus           <>, unstruct_t<Us>...>>
and in_v<bond::tabbed_as_p<                  xtd::     multiplies<>, unstruct_t<Us>...>>
and un_v<bond::tabbed_as_p<                  xtd::plus_multiplies<>, unstruct_t<Us>...>>
struct	differential<Us...>
:			differential<Us...,
				             xtd::multiplies<>>
{};
template <class ...Us> requires bond::devise_condensed_p<Us...>
and                  (...and un_v<xtd::named_operation<Us>>)
and in_v<bond::tabbed_as_p<                  xtd::plus           <>, unstruct_t<Us>...>>
and un_v<bond::tabbed_as_p<                  xtd::     multiplies<>, unstruct_t<Us>...>>
and un_v<bond::tabbed_as_p<                  xtd::plus_multiplies<>, unstruct_t<Us>...>>
struct	differential<Us...>
:			differential<Us...,
				xtd::plus<>>
{};

/***/
////////////////////////////////////////////////////////////////////////////////

template <class ...Us>
XTAL_VAL_(let) differential_f = [] XTAL_1FN_(call) (_detail::factory<differential_t, Us...>::make);


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
