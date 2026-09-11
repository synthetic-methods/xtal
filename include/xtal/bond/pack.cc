#pragma once
#include "./any.cc"

#include "../atom/all.hh"




#include "./pack.hh"
XTAL_ENV_(push)
namespace xtal::bond::_test
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

static_assert(pack_size_v<std::tuple<            >> == 0);
static_assert(pack_size_v<std::array<null_type, 0>> == 0);

static_assert(pack_size_q<std::tuple<            >>);
static_assert(pack_size_q<std::array<null_type, 0>>);


////////////////////////////////////////////////////////////////////////////////

TAG_("pack operation")
{
	TRY_("pack_item_f(std::complex{...})")
	{
		std::complex x{0, 1};
		TRUE_(0 == pack_item_f<0>(x));
		TRUE_(1 == pack_item_f<1>(x));

		TRUE_(0 == pack_item_f<0>(std::complex{0, 1}));
		TRUE_(1 == pack_item_f<1>(std::complex{0, 1}));

	}
};
TAG_("pack transposition")
{
	using  U_val = double;
	using  V_val = double;
	using  U_row = std::tuple<U_val, U_val, U_val, U_val>;
	using  V_row = atom::bundle_t<V_val[4]>;

	using UU_mtx = std::tuple<U_row, U_row, U_row, U_row>;
	using VU_mtx = std::tuple<V_row, V_row, V_row, V_row>;
	using VV_mtx = atom::bundle_t<V_row[4]>;
	using UV_mtx = atom::bundle_t<U_row[4]>;

	std::size_t constexpr M = 4;
	std::size_t constexpr N = 4;
	std::size_t constexpr K = 3;
	
	U_val y_[M][N*K]
	{	{0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C}
	,	{0x01, 0x05, 0x09, 0x0D, 0x11, 0x15, 0x19, 0x1D, 0x21, 0x25, 0x29, 0x2D}
	,	{0x02, 0x06, 0x0A, 0x0E, 0x12, 0x16, 0x1A, 0x1E, 0x22, 0x26, 0x2A, 0x2E}
	,	{0x03, 0x07, 0x0B, 0x0F, 0x13, 0x17, 0x1B, 0x1F, 0x23, 0x27, 0x2B, 0x2F}
	};
	V_row constexpr v00_{0x00, 0x01, 0x02, 0x03}; auto constexpr u00_ = v00_.template apply<U_row>();
	V_row constexpr v01_{0x04, 0x05, 0x06, 0x07}; auto constexpr u01_ = v01_.template apply<U_row>();
	V_row constexpr v02_{0x08, 0x09, 0x0A, 0x0B}; auto constexpr u02_ = v02_.template apply<U_row>();
	V_row constexpr v03_{0x0C, 0x0D, 0x0E, 0x0F}; auto constexpr u03_ = v03_.template apply<U_row>();

	V_row constexpr v10_{0x10, 0x11, 0x12, 0x13}; auto constexpr u10_ = v10_.template apply<U_row>();
	V_row constexpr v11_{0x14, 0x15, 0x16, 0x17}; auto constexpr u11_ = v11_.template apply<U_row>();
	V_row constexpr v12_{0x18, 0x19, 0x1A, 0x1B}; auto constexpr u12_ = v12_.template apply<U_row>();
	V_row constexpr v13_{0x1C, 0x1D, 0x1E, 0x1F}; auto constexpr u13_ = v13_.template apply<U_row>();

	V_row constexpr v20_{0x20, 0x21, 0x22, 0x23}; auto constexpr u20_ = v20_.template apply<U_row>();
	V_row constexpr v21_{0x24, 0x25, 0x26, 0x27}; auto constexpr u21_ = v21_.template apply<U_row>();
	V_row constexpr v22_{0x28, 0x29, 0x2A, 0x2B}; auto constexpr u22_ = v22_.template apply<U_row>();
	V_row constexpr v23_{0x2C, 0x2D, 0x2E, 0x2F}; auto constexpr u23_ = v23_.template apply<U_row>();

	/**/
	TRY_("bind")
	{
		U_val x_[M][N*K];
		auto mtx_0 = transpack_f<void_type[M]>(N, 0, x_);
		auto mtx_1 = transpack_f<void_type[M]>(N, 1, x_);
		auto mtx_2 = transpack_f<void_type[M]>(N, 2, x_);
	
		mtx_0[0] = u00_; mtx_1[0] = u10_; mtx_2[0] = u20_;
		mtx_0[1] = u01_; mtx_1[1] = u11_; mtx_2[1] = u21_;
		mtx_0[2] = u02_; mtx_1[2] = u12_; mtx_2[2] = u22_;
		mtx_0[3] = u03_; mtx_1[3] = u13_; mtx_2[3] = u23_;

		for (int i=0; i <   M; ++i)
		for (int j=0; j < K*N; ++j)
			TRUE_(x_[i][j] == y_[i][j]);
	}
	/***/
	/**/
	TRY_("bind with segment")
	{
		U_val x_[M][N*K];
		auto mtx_0 = transpack_f<void_type[M]>(N*K, 0, x_);
		auto mtx_n = mtx_0|xtd::ranges::views::segment<4>;
		auto mtx_o = mtx_n.begin();

		*(mtx_o++) = UU_mtx{u00_, u01_, u02_, u03_};
		*(mtx_o++) = UU_mtx{u10_, u11_, u12_, u13_};
		*(mtx_o++) = UU_mtx{u20_, u21_, u22_, u23_};

		for (int i=0; i <   M; ++i)
		for (int j=0; j < K*N; ++j)
			TRUE_(x_[i][j] == y_[i][j]);
	}
	/***/
	/**/
	TRY_("bind with segment atom")
	{
		U_val x_[M][N*K];
		auto mtx_0 = transpack_f<void_type[M]>(N*K, 0, x_);
		auto mtx_n = mtx_0|xtd::ranges::views::segment<4>;
		auto mtx_o = mtx_n.begin();

	//	Needs coercion or C++26's generic tuple assignment:
	//	*(mtx_o++) =           VV_mtx{v00_, v01_, v02_, v03_};
	//	*(mtx_o++) =           VV_mtx{v10_, v11_, v12_, v13_};
	//	*(mtx_o++) =           VV_mtx{v20_, v21_, v22_, v23_};

	//	*(mtx_o++) = (UU_mtx) UV_mtx{u00_, u01_, u02_, u03_};
	//	*(mtx_o++) = (UU_mtx) UV_mtx{u10_, u11_, u12_, u13_};
	//	*(mtx_o++) = (UU_mtx) UV_mtx{u20_, u21_, u22_, u23_};

		*(mtx_o++) = (UU_mtx) VU_mtx{v00_, v01_, v02_, v03_};
		*(mtx_o++) = (UU_mtx) VU_mtx{v10_, v11_, v12_, v13_};
		*(mtx_o++) = (UU_mtx) VU_mtx{v20_, v21_, v22_, v23_};

		for (int i=0; i <   M; ++i)
		for (int j=0; j < K*N; ++j)
			TRUE_(x_[i][j] == y_[i][j]);
	}
	/***/
}


////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
