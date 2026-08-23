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
template <         template <class> class F_>
XTAL_TYP_(new) bubble;

template <class U, template <class> class F_>
XTAL_TYP_(let) bubble_s = bond::compose_s<U, bubble<F_>>;


////////////////////////////////////////////////////////////////////////////////

template <template <class> class F_>
struct bubble
{
	template <class U>
	class epitype
	{
	public:
		using type = F_<U>;

	};
	template <extra_vector_q W>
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
		template <auto ...I>
		XTAL_VAL_(set) type_function(bond::seek_in_t<I...>) ->
			typename W::template form_t<F_<std::tuple_element_t<I, W>>...>;// TODO: Use `coelement`?

	public:
		XTAL_TYP_(set) type = XTAL_ALL_(type_function(bond::seek_to_t<std::tuple_size_v<W>>{}));

	};

	template <class W>
	using subtype = typename epitype<W>::type;

};


////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
