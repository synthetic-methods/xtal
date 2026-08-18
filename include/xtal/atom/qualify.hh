#pragma once
#include "./any.hh"

#include "./bucket.hh"




XTAL_ENV_(push)
namespace xtal::atom
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief   Applies the template to the `value_type` of the provided `subtype`.
*/
template <template <class> class F_>
struct qualify;

template <class U, template <class> class F_>
using qualify_s = bond::compose_s<U, qualify<F_>>;


////////////////////////////////////////////////////////////////////////////////

template <template <class> class F_>
struct qualify
{
	template <class U>
	class epitype
	{
	public:
		using type = F_<U>;

	};
	template <vector_array_q W>
	class epitype<W>
	{
		XTAL_VAL_(set) N = xtd::        extent_v<W>;
		XTAL_TYP_(set) U = xtd:: remove_extent_t<W>;
		XTAL_TYP_(set) V = std:: remove_cvref_t<U>;
		XTAL_TYP_(set) T = xtd::qualify_cvref_t<W, F_<V>[N]>;

	public:
		using type = T;
	
	};
	template <bucket_q W>
	class epitype<W>
	{
	public:
		using type
		=	XTAL_ALL_([]<auto ...I> (bond::seek_in_t<I...>)
			XTAL_0FN_(to) (typename W::template form_t<F_<std::tuple_element_t<I, W>>...>{})
				(bond::seek_to_t<std::tuple_size_v<W>>{}));

	};

	template <class W>
	using subtype = typename epitype<W>::type;

};


////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
