#pragma once
#include "./any.hh"






XTAL_ENV_(push)
namespace xtal::occur
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Associates an abstract view with underlying storage.
*/
template <class ..._s>	XTAL_TYP_(new) revise;
template <class ..._s>	XTAL_TYP_(let) revise_t = confined_t<revise<_s...>, bond::tag<revise>>;
template <class ..._s>	XTAL_TYP_(ask) revise_q = bond::tagged_as_p<revise, _s...>;


////////////////////////////////////////////////////////////////////////////////

template <iterable_q U_store>
struct revise<U_store> : revise<U_store, reiterated_t<U_store>>
{};
template <iterable_q U_store, iterable_q U_stock>
struct revise<U_store, U_stock>
{
	using superkind = bond::compose<void
	,	cell::refer<U_stock>
	,	cell::defer<U_stock>
	,	cell::defer<U_store>
	>;
	template <cell::any_q S>
	class subtype : public bond::compose_s<S, superkind>
	{
		using S_ = bond::compose_s<S, superkind>;

	public:// CONSTRUCT
	//	using S_::S_;
		using S_::self;

		XTAL_VAL_(delete) (subtype, noexcept=default)
//		XTAL_VAL_(create) (subtype, noexcept=default)
		XTAL_VAL_(move)   (subtype, noexcept=default)
		XTAL_VAL_(copy)   (subtype, noexcept=default)
		XTAL_VAL_(induce) (subtype, noexcept,subtype)
	//	XTAL_VAL_(reduce) (subtype, noexcept,S_)

		XTAL_VAL_(new,implicit)
		subtype()
		noexcept
		:	subtype{U_store()}
		{}
		XTAL_VAL_(new,explicit)
		subtype(auto &&...oo)
		noexcept
		:	subtype{U_store(), XTAL_REF_(oo)...}
		{}
		XTAL_VAL_(new,explicit)
		subtype(U_store o, auto &&...oo)
		noexcept
		:	S_{U_stock(o), XTAL_MOV_(o), XTAL_REF_(oo)...}
		{}

	public:// ACESS
		XTAL_VAL_(inline,let)
		store(U_store o, auto &&...oo)
		noexcept -> void
		{
			self(U_stock(o), XTAL_MOV_(o), XTAL_REF_(oo)...);
		}
		XTAL_FN2_(to) (XTAL_VAL_(return,inline,get) store(            ), S_::template head<constant_t<1>>())
		XTAL_FN2_(to) (XTAL_VAL_(return,inline,get) stock(auto &&...oo), S_::template head<constant_t<0>>(XTAL_REF_(oo)...))

		using store_type = U_store;
		using stock_type = U_stock;

	};
};


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
