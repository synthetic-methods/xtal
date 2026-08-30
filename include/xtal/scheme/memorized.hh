#pragma once
#include "./any.hh"

#include "../atom/blob.hh"




XTAL_ENV_(push)
namespace xtal::scheme
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Provides local arena-like storage via `memory()` using `atom::blob`.
*/
template <typename ...Ts>	XTAL_TYP_(new) memorized;
template <typename ...Ts>	XTAL_TYP_(let) memorized_t = confined_t<memorized<Ts...>>;
template <typename ..._s>	XTAL_TYP_(ask) memorized_q = bond::tagged_as_p<memorized, _s...>;


////////////////////////////////////////////////////////////////////////////////

template <class ...Ts>
struct memorized
{
	using superkind = bond::compose<bond::tag<memorized>
	,	defer<atom::blob_t<Ts...>>
	>;
	template <cell::any_q S>
	class subtype : public bond::compose_s<S, superkind>
	{
		using S_ = bond::compose_s<S, superkind>;

	public:// CONSTRUCT
		using S_::S_;

	public:// ACCESS
		using S_::head;

		XTAL_FN2_(to) (template <class V> requires variable_q<V>
		XTAL_VAL_(return,inline,get) memory1(), get<0>(memory<V>()))
		///<\returns	The contents of `memory` as the value `V &`.

		XTAL_FN2_(to) (template <class V> requires variable_q<V>
		XTAL_VAL_(return,inline,get) memory1(V const &v), get<0>(head().form(v)))
		///<\returns	The contents of `memory` as the value `V` prior to replacement with `vv`.

		XTAL_FN2_(to) (template <class ...Vs> requires variable_q<Vs...>
		XTAL_VAL_(return,inline,get) memory(), head().template form<Vs...>())
		///<\returns	The contents of `memory` as a tuple of `Vs &...`.

		XTAL_FN2_(to) (template <class ...Vs> requires variable_q<Vs...>
		XTAL_VAL_(return,inline,get) memory(Vs const &...vs), head().form(vs...))
		///<\returns	The contents of `memory` as a tuple of `Vs  ...` prior to replacement with `vs...`.

		template <auto u>
		XTAL_VAL_(inline,let) memory(                 ) noexcept -> void {head().fill(u  );}///< Clears/fills `memory` with the given `byte`.
		XTAL_VAL_(inline,let) memory(constant_t<>     ) noexcept -> void {head().fill(0  );}///< Clears/fills `memory` with the given `byte`.
		XTAL_VAL_(inline,let) memory(constant_q auto f) noexcept -> void {head().fill(f());}///< Clears/fills `memory` with the given `byte`.

	};
};
template <class ...Ts> requires (0 == sizeof...(Ts) or 0 == sizeof(std::tuple<Ts...>))
struct memorized<Ts...> : bond::compose<>
{
};

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
