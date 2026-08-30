#pragma once
#include "./any.cc"
#include "./store.hh"// testing...





XTAL_ENV_(push)
namespace xtal::atom::_test
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////

TAG_("store")
{
	TRY_("assignment")
	{
		using U_sigma = typename bond::fit<>::sigma_type;
		using U_alpha = typename bond::fit<>::alpha_type;

		using U_store = store_t<U_alpha[128]>;
		using U_vector = std::vector<U_alpha>;

		auto const zhs = U_store{7, 8, 9};
		auto       yhs = U_store{4, 5, 6};
		auto       xhs = U_store{1, 2, 3};
		TRUE_(equal_f(xhs, U_vector{1, 2, 3}));
		
		xhs = yhs;// copy
		TRUE_(equal_f(xhs, U_vector{4, 5, 6}));

		xhs = zhs;// copy
		TRUE_(equal_f(xhs, U_vector{7, 8, 9}));

		xhs = U_store{3, 5, 7};// move
		TRUE_(equal_f(xhs, U_vector{3, 5, 7}));

	}
	TRY_("mutation")
	{
		using U_sigma = typename bond::fit<>::sigma_type;
		using U_alpha = typename bond::fit<>::alpha_type;

		using U_store = store_t<U_alpha[128]>;
		using U_vector = std::vector<U_alpha>;

		auto xs = U_store{0, 1, 2, 3, 4};
		auto x_ = xs.begin();

		xs.erase(std::next(x_, 2));
		TRUE_(equal_f(xs, U_vector{0, 1, 3, 4}));

		xs.erase(std::next(x_, 1), std::next(x_, 3));
		TRUE_(equal_f(xs, U_vector{0, 4}));

		xs.insert(std::next(x_, 1), {1, 2, 3});
		TRUE_(equal_f(xs, U_vector{0, 1, 2, 3, 4}));

		xs.insert(std::next(x_, 4), std::next(x_, 1), std::next(x_, 4));
		TRUE_(equal_f(xs, U_vector{0, 1, 2, 3, 1, 2, 3, 4}));

	}
	TRY_("reinterpretation")
	{
		using U_sigma = typename bond::fit<>::sigma_type;
		using U_alpha = typename bond::fit<>::alpha_type;
		using W_alpha = std::array<U_alpha, 3>;

		using W_vector = std::vector<W_alpha>;
		using W_store = store_t<W_alpha[3]>;
		using M_store =  bundle_t<W_alpha[3]>;

		auto  xs = W_store{{0x0, 0x1, 0x2}, {0x3, 0x4, 0x5}, {0x5, 0x6, 0x7}};// `capacity() < 4`
		auto &ys = reinterpret_cast<M_store &>(xs);

		TRUE_(xs[0] == ys[0]);
		TRUE_(xs[1] == ys[1]);
		TRUE_(xs[2] == ys[2]);

	}
}


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
