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
template <class     ...Us>	XTAL_TYP_(new) differential_multiplies;
template <class     ...Us>	XTAL_TYP_(new) differential_plus;
template <class     ...Us>	XTAL_TYP_(new) differential;

template <class     ...Us>	XTAL_TYP_(let) differential_multiplies_t = typename differential_multiplies <Us...>::type;
template <class     ...Us>	XTAL_TYP_(let) differential_plus_t       = typename differential_plus       <Us...>::type;
template <class     ...Us>	XTAL_TYP_(let) differential_t            = typename differential            <Us...>::type;

template <class     ...Ts>	XTAL_TYP_(ask) differential_multiplies_q = bond::tag_inner_fixed_p<differential_multiplies_t , Ts...>;
template <class     ...Ts>	XTAL_TYP_(ask) differential_plus_q       = bond::tag_inner_fixed_p<differential_plus_t       , Ts...>;
template <class     ...Ts>	XTAL_TYP_(ask) differential_q            = differential_multiplies_q<Ts...> or differential_plus_q<Ts...>;


////////////////////////////////////////////////////////////////////////////////

template <class ...Us>
struct differential
{
	template <class T>
	using endotype = typename quantity<Us...>::template homotype<T>;

	template <class T>
	using holotype = bond::compose_s<endotype<T>
	,	bond::tag<differential_t>
	>;
	using     type = bond::derive_t<holotype>;

};
template <class ...Us> requires un_v<bond::devise_condensed_p<Us...>>
struct differential<Us ...> : bond::devise_condensed_s<differential, Us...>
{};


////////////////////////////////////////////////////////////////////////////////

template <class ...Us>
struct differential_plus
{
	template <class T>
	using endotype = typename quantity_plus<Us...>::template homotype<T>;

	template <class T>
	using holotype = bond::compose_s<endotype<T>
//	,	differential<Us...>::template homotype<T>
	,	bond::tag<differential_plus_t>
	>;
	template <class T>
	class homotype : public holotype<T>
	{
		using S_ = holotype<T>;
		using A_ = typename S_:: archetype;

	public:// CONSTRUCT
		using S_::S_;

		using typename S_::value_type;
		using typename S_::scale_type;

	public:// ACCESS
		using S_::size;
		using S_::self;
		using S_::twin;
	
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
				S_::template element<0 + I{}>() += S_::template element<1 + I{}>();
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
				S_::template element<0 + I{}>() -= S_::template element<1 + I{}>();
			});
			return self();
		}

	};
	using type = bond::derive_t<homotype>;

};
template <class ...Us> requires un_v<bond::devise_condensed_p<Us...>>
struct differential_plus<Us ...> : bond::devise_condensed_s<differential_plus, Us...>
{};


////////////////////////////////////////////////////////////////////////////////

template <class ...Us>
struct differential_multiplies
{
	template <class T>
	using endotype = typename quantity_multiplies<Us...>::template homotype<T>;

	template <class T>
	using holotype = bond::compose_s<endotype<T>
//	,	differential<Us...>::template homotype<T>
	,	bond::tag<differential_multiplies_t>
	>;
	template <class T>
	class homotype : public holotype<T>
	{
		using S_ = holotype<T>;
		using A_ = typename S_:: archetype;

	public:// CONSTRUCT
		using S_::S_;

		using typename S_::value_type;
		using typename S_::scale_type;

	public:// ACCESS
		using S_::size;
		using S_::self;
		using S_::twin;
	
	public:// OPERATE
		
		XTAL_VAL_(inline,let) operator++(int)
		noexcept -> auto {auto t = twin(); operator++(); return t;}
		
		XTAL_VAL_(inline,let) operator--(int)
		noexcept -> auto {auto t = twin(); operator--(); return t;}

		/*!
		\brief  	Produces the successor by pairwise addition from `begin()` to `end()`,
		assuming the entries of `this` are finite exponents.
		*/
		XTAL_VAL_(inline,let)
		operator ++ ()
		noexcept -> T &
		{
			bond::seek_to_e<(int) size - 1>([this]<constant_q I> (I)
			XTAL_0FN -> void {
				S_::template element<0 + I{}>() *= S_::template element<1 + I{}>();
			});
			return self();
		}
		/*!
		\brief  	Produces the predecessor by pairwise subtraction from `end()` to `begin()`,
		assuming the entries of `this` are finite exponents.
		*/
		XTAL_VAL_(inline,let)
		operator -- ()
		noexcept -> T &
		{
			bond::seek_to_e<1 - (int) size>([this]<constant_q I> (I)
			XTAL_0FN -> void {
				S_::template element<0 + I{}>() /= S_::template element<1 + I{}>();
			});
			return self();
		}

	};
	using type = bond::derive_t<homotype>;

};
template <class ...Us> requires un_v<bond::devise_condensed_p<Us...>>
struct differential_multiplies<Us ...> : bond::devise_condensed_s<differential_multiplies, Us...>
{};


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

XTAL_VAL_(let) differential_f                 = [] XTAL_1FN_(call) (_detail::factory<differential_t >::make);
XTAL_VAL_(let) differential_plus_f            = [] XTAL_1FN_(call) (_detail::factory<differential_plus_t            >::make);
XTAL_VAL_(let) differential_multiplies_f      = [] XTAL_1FN_(call) (_detail::factory<differential_multiplies_t      >::make);

template <extra_scalar_q  ...Us> requires     integral_variable_q   <               Us...          > struct differential<Us...> : differential_plus      <Us...> {};
template <extra_vector_q     Us> requires     integral_variable_q   <typename fixed<Us>::value_type> struct differential<Us   > : differential_plus      <Us   > {};
template <extra_scalar_q  ...Us> requires differential_plus_q       <               Us...          > struct differential<Us...> : differential_plus      <Us...> {};
template <extra_vector_q     Us> requires differential_plus_q       <typename fixed<Us>::value_type> struct differential<Us   > : differential_plus      <Us   > {};
template <extra_scalar_q  ...Us> requires differential_multiplies_q <               Us...          > struct differential<Us...> : differential_multiplies<Us...> {};
template <extra_vector_q     Us> requires differential_multiplies_q <typename fixed<Us>::value_type> struct differential<Us   > : differential_multiplies<Us   > {};

template <class     ...Us> struct differential<xtd::plus_multiplies <Us>   ...> : differential            <Us...  > {};///<\brief Resolves as `differential`.;
template <class U, auto N> struct differential<xtd::plus_multiplies <U >   [N]> : differential            <U   [N]> {};///<\brief Resolves as `differential`.
template <class U, auto N> struct differential<xtd::plus_multiplies <U >(&)[N]> : differential            <U(&)[N]> {};///<\brief Resolves as `differential`.

template <class     ...Us> struct differential<std::plus            <Us>   ...> : differential_plus       <Us...  > {};///<\brief Resolves as `differential_plus`.;
template <class U, auto N> struct differential<std::plus            <U >   [N]> : differential_plus       <U   [N]> {};///<\brief Resolves as `differential_plus`.
template <class U, auto N> struct differential<std::plus            <U >(&)[N]> : differential_plus       <U(&)[N]> {};///<\brief Resolves as `differential_plus`.

template <class     ...Us> struct differential<std::     multiplies <Us>   ...> : differential_multiplies <Us...  > {};///<\brief Resolves as `differential_multiplies`.;
template <class U, auto N> struct differential<std::     multiplies <U >   [N]> : differential_multiplies <U   [N]> {};///<\brief Resolves as `differential_multiplies`.
template <class U, auto N> struct differential<std::     multiplies <U >(&)[N]> : differential_multiplies <U(&)[N]> {};///<\brief Resolves as `differential_multiplies`.


////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
