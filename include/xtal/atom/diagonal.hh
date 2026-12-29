#pragma once
#include "./any.hh"
#include "./quantity.hh"





XTAL_ENV_(push)
namespace xtal::atom
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Extends `quantity<std::plus_multiplies<>>` with scalar construction/coercion.
*/
template <         class ...Us>	XTAL_TYP_(new)	diagonal;
template <         class ...Us>	XTAL_TYP_(let)	diagonal_t = typename diagonal<Us...>::type; ///<\brief  Type-factory for `diagonal`.
template <class T, class ...Ks>	XTAL_TYP_(ask) diagonal_q = bond::tagged_as_p<diagonal_t, T    > and bond::tabbed_as_q<T, Ks...>;
template <class K, class ...Ts>	XTAL_TYP_(ask) diagonal_p = bond::tagged_as_p<diagonal_t, Ts...> and bond::tabbed_as_p<K, Ts...>;

XTAL_VAL_(let) diagonal_f = []
XTAL_1FN_(call) (_detail::factory<diagonal_t>::make);


////////////////////////////////////////////////////////////////////////////////

template <class ...Us> requires un_v<bond::devise_condensed_p<        Us...>>
struct diagonal<Us...> :             bond::devise_condensed_s<diagonal, Us...>
{};
template <class ...Us> requires in_v<bond::devise_condensed_p<Us...>> and un_q<xtd::plus_multiplies<>, Us...>
struct diagonal<Us...> : diagonal<Us..., xtd::plus_multiplies<>, xtd::plus<>, xtd::multiplies<>>
{};
template <class ...Us> requires in_v<bond::devise_condensed_p<Us...>> and in_q<xtd::plus_multiplies<>, Us...>
struct diagonal<Us...>
{
	template <class T>
	using endotype = typename quantity<Us...>::template homotype<T>;

	template <class T>
	using holotype = bond::compose_s<endotype<T>
	,	bond::tag<diagonal_t>
	>;
	template <class T>
	class homotype : public holotype<T>
	{
		using S_ = holotype<T>;
		using A_ = typename S_:: archetype;
		using V_ = typename S_::scale_type;
		using U_ = typename S_::value_type;
		using U0 = typename S_::template tuple_element<0>::type;
		static auto constexpr N_ = static_cast<int>(S_::size());

		using U_fit = bond::fit<U0>;
		using sigma_type = typename U_fit::sigma_type;
		using delta_type = typename U_fit::delta_type;
		using alpha_type = typename U_fit::alpha_type;

	public:// ACCESS
		using S_::size;
		using S_::self;
		using S_::twin;

		using typename S_::value_type;
		using typename S_::scale_type;

	private:
		using U_arg = complete_t<value_type, scale_type>;

	public:// CONSTRUCT
		using S_::S_;

 		XTAL_VAL_(new,inline,implicit)
		homotype(U_arg const u)
 		noexcept
		:	S_([=]<auto ...I> (bond::seek_in_t<I...>)
			XTAL_0FN_(to) (A_{bond::seek_around_f<I>(u)...})
				(bond::seek_to_t<size>{}))
 		{
 		}

	};
	using type = bond::derive_t<homotype>;

};


////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
