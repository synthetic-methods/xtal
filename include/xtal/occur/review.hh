#pragma once
#include "./any.hh"






XTAL_ENV_(push)
namespace xtal::occur
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

template <class ..._s>	XTAL_TYP_(new) review;
template <class ..._s>	XTAL_TYP_(let) review_t = confined_t<review<_s...>, bond::tag<review>>;
template <class ..._s>	XTAL_TYP_(ask) review_q = bond::tagged_as_p<review, _s...>;


////////////////////////////////////////////////////////////////////////////////

XTAL_VAL_(let) review_f = []<class ...Us> (Us &&...us)
XTAL_0FN_(to) (review_t<XTAL_NOM_(Us)...>(XTAL_REF_(us)...));

////////////////////////////////////////////////////////////////////////////////

template <class W> requires in_v<1, reiterated_q<W>, counted_q<W>>
struct review<W>
{
	using superkind = confer<W>;

	template <class S>
	class subtype : public bond::compose_s<S, superkind>
	{
		static_assert(any_q<S>);
		using S_ = bond::compose_s<S, superkind>;

	public:
		using S_::S_;
		using S_::self;
		using S_::head;

		XTAL_FN4_(then) (subtype, XTAL_VAL_(return,inline,get) view, [] (auto &&o, auto &&...oo)
		XTAL_0FN_(to) (XTAL_REF_(o).head(XTAL_REF_(oo)...)))

		XTAL_FN2_(to) (XTAL_VAL_(return,inline,get)
		subview(auto &&...oo),
		review_f(S_::subhead(XTAL_REF_(oo)...)))

	};
};
template <class W> requires un_v<1, reiterated_q<W>, counted_q<W>>
struct review<W> : review<reiterated_t<W>>
{};


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
