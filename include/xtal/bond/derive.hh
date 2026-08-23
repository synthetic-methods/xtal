#pragma once
#include "./any.hh"
#include "./compose.hh"





XTAL_ENV_(push)
namespace xtal::bond
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Binds the derived `(?sub)?type`s with the CRTP-template `template <class T> class _t`.
*/
template <         template <class> class _t>	struct  derive;
template <         template <class> class _t>	using   derive_t	=  typename derive<_t>::type;
template <class S, template <class> class _t>	using   derive_s	=  bond::compose_s<S, derive<_t>>;


////////////////////////////////////////////////////////////////////////////////

template <template <class> class _t>
struct derive
{
	template <class S>
	class subtype : public bond::compose_s<S, _t<subtype<S>>>
	{
		using S_ = bond::compose_s<S, _t<subtype<S>>>;
		
	public:
		using S_::S_;

	};
	class type : public _t<type>
	{
		using S_ = _t<type>;
		
	public:
		using S_::S_;

	};
};


////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
