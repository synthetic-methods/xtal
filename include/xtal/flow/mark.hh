#pragma once
#include "./any.hh"

#include "../cell/header.hh"




XTAL_ENV_(push)
namespace xtal::flow
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Governs upstream access via `flow::mask`.
*/
template <class ..._s>	struct  mark;
template <class ..._s>	using   mark_s = bond::compose_s<let_t< _s...>, mark<>>;
template <class ..._s>	concept mark_q = bond::identify_tag_p<mark_s, _s...>;
template <           >	struct  mark<> : cell::header<size_type, bond::tag<mark_s>> {};

template <class ..._s>	concept mark_unit_q = (mark_q<_s...> and...and different_q<_s, mark_s<>>);
template <class ..._s>	concept mark_null_q = (mark_q<_s...> and...and      same_q<_s, mark_s<>>);


////////////////////////////////////////////////////////////////////////////////

XTAL_VAL_(let) mark_f = [] XTAL_1FN_(call) (mark_s<>);


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
