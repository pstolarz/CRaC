/*
 * Copyright (c) 2022-2026 Piotr Stolarz
 * CRaC: C++17 Cyclic Redundancy Check (CRC) template library.
 *
 * Distributed under the 2-clause BSD License (the License)
 * see accompanying file LICENSE for details.
 *
 * This software is distributed WITHOUT ANY WARRANTY; without even the
 * implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the License for more information.
 */
/*
 * Compile-time tester. To be included from the library header only.
 */

namespace {

// std::is_same counterpart
template<typename T1, typename T2> struct is_same { constexpr static bool value = false; };
template<typename T> struct is_same<T, T> { constexpr static bool value = true; };
template<typename T1, typename T2> constexpr static bool is_same_v = is_same<T1, T2>::value;

//
// CRC output types test
//
static_assert(is_same_v<CRC1::type, uint8_t>);
static_assert(is_same_v<CRC3_GSM::type, uint8_t>);
static_assert(is_same_v<CRC4_ITU::type, uint8_t>);
static_assert(is_same_v<CRC5_USB::type, uint8_t>);
static_assert(is_same_v<CRC6_ITU::type, uint8_t>);
static_assert(is_same_v<CRC7::type, uint8_t>);
static_assert(is_same_v<CRC8::type, uint8_t>);
static_assert(is_same_v<CRC10_GSM::type, uint16_t>);
static_assert(is_same_v<CRC11_UMTS::type, uint16_t>);
static_assert(is_same_v<CRC12_DECT::type, uint16_t>);
static_assert(is_same_v<CRC13_BBC::type, uint16_t>);
static_assert(is_same_v<CRC14_GSM::type, uint16_t>);
static_assert(is_same_v<CRC15::type, uint16_t>);
static_assert(is_same_v<CRC16_DECT_R::type, uint16_t>);
static_assert(is_same_v<CRC17_CAN_FD::type, uint32_t>);
static_assert(is_same_v<CRC21_CAN_FD::type, uint32_t>);
static_assert(is_same_v<CRC24_BLE::type, uint32_t>);
static_assert(is_same_v<CRC30_CDMA::type, uint32_t>);
static_assert(is_same_v<CRC31_PHILIPS::type, uint32_t>);
static_assert(is_same_v<CRC32_XFER::type, uint32_t>);
static_assert(is_same_v<CRC40_GSM::type, uint64_t>);
static_assert(is_same_v<CRC64_GO_ISO::type, uint64_t>);
#ifdef _CRAC_USE_EXTINT
static_assert(is_same_v<CRC82_DARC::type, __uint128_t>);
#endif

// runtime objects size tester
template<typename Crc>
struct test_rt_sizes: Crc
{
    constexpr static bool do_test()
    {
        if (sizeof(typename Crc::block_eng) != sizeof(typename Crc::type))
            return false;

        if constexpr (Crc::lut_type == crc_lut_e::LUT256) {
            return (sizeof(Crc::lut) == 256 * sizeof(typename Crc::type));
        } else if constexpr (Crc::lut_type == crc_lut_e::LUT16) {
            return (sizeof(Crc::lut) == 16 * sizeof(typename Crc::type));
        } else {
            return (sizeof(Crc::lut) == 32 * sizeof(typename Crc::type));
        }
    }

    constexpr static bool value = do_test();
};

template<typename Crc>
constexpr static bool test_rt_sizes_v = test_rt_sizes<Crc>::value;

//
// Runtime objects size test
//
static_assert(test_rt_sizes_v<CRC1>);
static_assert(test_rt_sizes_v<CRC3_GSM>);
static_assert(test_rt_sizes_v<CRC4_ITU>);
static_assert(test_rt_sizes_v<CRC5_USB>);
static_assert(test_rt_sizes_v<CRC6_ITU>);
static_assert(test_rt_sizes_v<CRC7>);
static_assert(test_rt_sizes_v<CRC8>);
static_assert(test_rt_sizes_v<CRC10_GSM>);
static_assert(test_rt_sizes_v<CRC11_UMTS>);
static_assert(test_rt_sizes_v<CRC12_DECT>);
static_assert(test_rt_sizes_v<CRC13_BBC>);
static_assert(test_rt_sizes_v<CRC14_GSM>);
static_assert(test_rt_sizes_v<CRC15>);
static_assert(test_rt_sizes_v<CRC16_DECT_R>);
static_assert(test_rt_sizes_v<CRC17_CAN_FD>);
static_assert(test_rt_sizes_v<CRC21_CAN_FD>);
static_assert(test_rt_sizes_v<CRC24_BLE>);
static_assert(test_rt_sizes_v<CRC30_CDMA>);
static_assert(test_rt_sizes_v<CRC31_PHILIPS>);
static_assert(test_rt_sizes_v<CRC32_XFER>);
static_assert(test_rt_sizes_v<CRC40_GSM>);
static_assert(test_rt_sizes_v<CRC64_GO_ISO>);
#ifdef _CRAC_USE_EXTINT
static_assert(test_rt_sizes_v<CRC82_DARC>);
#endif

// non-standard CRC w/o check-value provided
using CRC5_TEST = crc_algo<5, 0x15, false, false, 0, 0>;
static_assert(CRC5_TEST::check_val == 0x1c);

// CRC on bits validation tester
template<typename Crc>
struct test_crc_bits: Crc
{
    constexpr static bool do_test()
    {
        using CRC =
            crc_algo_poly<Crc::bits, Crc::poly, Crc::refl_in, Crc::lut_type>;

        constexpr uint64_t in =
            0b11011101'11101111'10111111'01111111'01111111'10111111'11110111'11111111;

        constexpr uint8_t in_le[] = {
            0b11111111, 0b11110111, 0b10111111, 0b01111111,
            0b01111111, 0b10111111, 0b11101111, 0b11011101
        };
        constexpr uint8_t in_be[] = {
            0b11011101, 0b11101111, 0b10111111, 0b01111111,
            0b01111111, 0b10111111, 0b11110111, 0b11111111
        };

        if constexpr (CRC::refl_in)
        {
            auto crc = CRC::calc_bits(0b011111111111, 12, 0);
            crc = CRC::calc_bits(0b01111111111, 11, crc);
            crc = CRC::calc_bits(0b011111111, 9, crc);
            crc = CRC::calc_bits(0b01111111, 8, crc);
            crc = CRC::calc_bits(0b0111111, 7, crc);
            crc = CRC::calc_bits(0b011111, 6, crc);
            crc = CRC::calc_bits(0b01111, 5, crc);
            crc = CRC::calc_bits(0b0111, 4, crc);
            crc = CRC::calc_bits(0b111, 2, crc);    // MSB ignored

            return (CRC::calc(in_le, sizeof(in_le), 0) == crc) &&
                (CRC::calc_bits(in, 8 * sizeof(in), 0) == crc);
        } else
        {
            auto crc = CRC::calc_bits(0b111, 2, 0); // MSB ignored
            crc = CRC::calc_bits(0b0111, 4, crc);
            crc = CRC::calc_bits(0b01111, 5, crc);
            crc = CRC::calc_bits(0b011111, 6, crc);
            crc = CRC::calc_bits(0b0111111, 7, crc);
            crc = CRC::calc_bits(0b01111111, 8, crc);
            crc = CRC::calc_bits(0b011111111, 9, crc);
            crc = CRC::calc_bits(0b01111111111, 11, crc);
            crc = CRC::calc_bits(0b011111111111, 12, crc);

            return (CRC::calc(in_be, sizeof(in_be), 0) == crc) &&
                (CRC::calc_bits(in, 8 * sizeof(in), 0) == crc);
        }
    }

    constexpr static bool value = do_test();
};

template<typename Crc>
constexpr static bool test_crc_bits_v = test_crc_bits<Crc>::value;

static_assert(test_crc_bits_v<CRC1>);
static_assert(test_crc_bits_v<CRC3_GSM>);
static_assert(test_crc_bits_v<CRC3_ROHC>);
static_assert(test_crc_bits_v<CRC4_ITU>);
static_assert(test_crc_bits_v<CRC4_INTERLAKEN>);
static_assert(test_crc_bits_v<CRC5_USB>);
static_assert(test_crc_bits_v<CRC5_EPC>);
static_assert(test_crc_bits_v<CRC5_ITU>);
static_assert(test_crc_bits_v<CRC6_ITU>);
static_assert(test_crc_bits_v<CRC6_CDMA2000_B>);
static_assert(test_crc_bits_v<CRC6_DARC>);
static_assert(test_crc_bits_v<CRC6_NR>);
static_assert(test_crc_bits_v<CRC6_CDMA2000_A>);
static_assert(test_crc_bits_v<CRC6_GSM>);
static_assert(test_crc_bits_v<CRC7>);
static_assert(test_crc_bits_v<CRC7_UMTS>);
static_assert(test_crc_bits_v<CRC7_ROHC>);
static_assert(test_crc_bits_v<CRC7_MVB>);
static_assert(test_crc_bits_v<CRC8>);
static_assert(test_crc_bits_v<CRC8_HDLC>);
static_assert(test_crc_bits_v<CRC8_ITU>);
static_assert(test_crc_bits_v<CRC8_ROHC>);
static_assert(test_crc_bits_v<CRC8_EBU>);
static_assert(test_crc_bits_v<CRC8_GSM_A>);
static_assert(test_crc_bits_v<CRC8_HITAG>);
static_assert(test_crc_bits_v<CRC8_ICODE>);
static_assert(test_crc_bits_v<CRC8_MIFRAME_MAD>);
static_assert(test_crc_bits_v<CRC8_SAE_J1850>);
static_assert(test_crc_bits_v<CRC8_AUTOSAR>);
static_assert(test_crc_bits_v<CRC8_OPENSAFETY>);
static_assert(test_crc_bits_v<CRC8_MAXIM>);
static_assert(test_crc_bits_v<CRC8_NRSC5>);
static_assert(test_crc_bits_v<CRC8_DARC>);
static_assert(test_crc_bits_v<CRC8_GSM_B>);
static_assert(test_crc_bits_v<CRC8_CDMA2000>);
static_assert(test_crc_bits_v<CRC8_LTE>);
static_assert(test_crc_bits_v<CRC8_WCDMA>);
static_assert(test_crc_bits_v<CRC8_DVB_S2>);
static_assert(test_crc_bits_v<CRC8_BLUETOOTH>);
static_assert(test_crc_bits_v<CRC10_GSM>);
static_assert(test_crc_bits_v<CRC10>);
static_assert(test_crc_bits_v<CRC10_CDMA2000>);
static_assert(test_crc_bits_v<CRC11_UMTS>);
static_assert(test_crc_bits_v<CRC11>);
static_assert(test_crc_bits_v<CRC11_NR>);
static_assert(test_crc_bits_v<CRC12_DECT>);
static_assert(test_crc_bits_v<CRC12_UMTS>);
static_assert(test_crc_bits_v<CRC12_GSM>);
static_assert(test_crc_bits_v<CRC12_CDMA2000>);
static_assert(test_crc_bits_v<CRC13_BBC>);
static_assert(test_crc_bits_v<CRC14_GSM>);
static_assert(test_crc_bits_v<CRC14_DARC>);
static_assert(test_crc_bits_v<CRC15>);
static_assert(test_crc_bits_v<CRC15_MPT1327>);
static_assert(test_crc_bits_v<CRC16_DECT_R>);
static_assert(test_crc_bits_v<CRC16_DECT_X>);
static_assert(test_crc_bits_v<CRC16_NRSC5>);
static_assert(test_crc_bits_v<CRC16_AUG_CCITT>);
static_assert(test_crc_bits_v<CRC16_CCITT_FALSE>);
static_assert(test_crc_bits_v<CRC16_GENIBUS>);
static_assert(test_crc_bits_v<CRC16_GSM>);
static_assert(test_crc_bits_v<CRC16_ISO_IEC14443_3_A>);
static_assert(test_crc_bits_v<CRC16_KERMIT>);
static_assert(test_crc_bits_v<CRC16_MCRF4XX>);
static_assert(test_crc_bits_v<CRC16_RIELLO>);
static_assert(test_crc_bits_v<CRC16_TMS37157>);
static_assert(test_crc_bits_v<CRC16_X25>);
static_assert(test_crc_bits_v<CRC16_XMODEM>);
static_assert(test_crc_bits_v<CRC16_PROFIBUS>);
static_assert(test_crc_bits_v<CRC16_CHAKRAVARTY>);
static_assert(test_crc_bits_v<CRC16_DNP>);
static_assert(test_crc_bits_v<CRC16_EN13757>);
static_assert(test_crc_bits_v<CRC16_M17>);
static_assert(test_crc_bits_v<CRC16_OPENSAFETY_A>);
static_assert(test_crc_bits_v<CRC16_LJ1200>);
static_assert(test_crc_bits_v<CRC16_OPENSAFETY_B>);
static_assert(test_crc_bits_v<CRC16_ARC>);
static_assert(test_crc_bits_v<CRC16_BUYPASS>);
static_assert(test_crc_bits_v<CRC16_CMS>);
static_assert(test_crc_bits_v<CRC16_DDS110>);
static_assert(test_crc_bits_v<CRC16_MAXIM>);
static_assert(test_crc_bits_v<CRC16_MODBUS>);
static_assert(test_crc_bits_v<CRC16_USB>);
static_assert(test_crc_bits_v<CRC16_T10_DIF>);
static_assert(test_crc_bits_v<CRC16_CDMA2000>);
static_assert(test_crc_bits_v<CRC16_ARINC>);
static_assert(test_crc_bits_v<CRC16_TELEDISK>);
static_assert(test_crc_bits_v<CRC17_CAN_FD>);
static_assert(test_crc_bits_v<CRC21_CAN_FD>);
static_assert(test_crc_bits_v<CRC24_BLE>);
static_assert(test_crc_bits_v<CRC24_INTERLAKEN>);
static_assert(test_crc_bits_v<CRC24_FLEXRAY_A>);
static_assert(test_crc_bits_v<CRC24_FLEXRAY_B>);
static_assert(test_crc_bits_v<CRC24_LTE_B>);
static_assert(test_crc_bits_v<CRC24_OS9>);
static_assert(test_crc_bits_v<CRC24>);
static_assert(test_crc_bits_v<CRC24_LTE_A>);
static_assert(test_crc_bits_v<CRC24_NR_C>);
static_assert(test_crc_bits_v<CRC30_CDMA>);
static_assert(test_crc_bits_v<CRC31_PHILIPS>);
static_assert(test_crc_bits_v<CRC32_XFER>);
static_assert(test_crc_bits_v<CRC32>);
static_assert(test_crc_bits_v<CRC32_BZIP2>);
static_assert(test_crc_bits_v<CRC32_EDC>);
static_assert(test_crc_bits_v<CRC32_JAMCRC>);
static_assert(test_crc_bits_v<CRC32_MPEG2>);
static_assert(test_crc_bits_v<CRC32_POSIX>);
static_assert(test_crc_bits_v<CRC32_C>);
static_assert(test_crc_bits_v<CRC32_K2>);
static_assert(test_crc_bits_v<CRC32_MEF>);
static_assert(test_crc_bits_v<CRC32_CDROM_EDC>);
static_assert(test_crc_bits_v<CRC32_Q>);
static_assert(test_crc_bits_v<CRC32_D>);
static_assert(test_crc_bits_v<CRC32_AUTOSAR>);
static_assert(test_crc_bits_v<CRC40_GSM>);
static_assert(test_crc_bits_v<CRC64_GO_ISO>);
static_assert(test_crc_bits_v<CRC64_MS>);
static_assert(test_crc_bits_v<CRC64>);
static_assert(test_crc_bits_v<CRC64_WE>);
static_assert(test_crc_bits_v<CRC64_XZ>);
static_assert(test_crc_bits_v<CRC64_REDIS>);
#ifdef _CRAC_USE_EXTINT
static_assert(test_crc_bits_v<CRC82_DARC>);
#endif

} // unnamed namespace
