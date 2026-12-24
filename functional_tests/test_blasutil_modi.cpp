// This file is part of Eigen, a lightweight C++ template library
// for linear algebra.
//
// Copyright (C) 2020 Everton Constantino <everton.constantino@ibm.com>
//
// This Source Code Form is subject to the terms of the Mozilla
// Public License v. 2.0. If a copy of the MPL was not distributed
// with this file, You can obtain one at http://mozilla.org/MPL/2.0/

// [VERIFICATION] Use 7 x 8 and offset (2,3) within the original ranges for stable comparison counts. Compare every packet lane.
#include "support/support.hpp"
#include <algorithm>

using namespace Eigen;

#line 16 "upstream/test/blasutil.cpp"
#if EIGEN_GNUC_AT_LEAST(6,0)
    #pragma GCC diagnostic ignored "-Wignored-attributes"
#endif

#define GET(i,j) (StorageOrder == RowMajor ? (i)*stride + (j) : (i) + (j)*stride)
#define SCATTER(i,j,k) (StorageOrder == RowMajor ? ((i)+(k))*stride + (j) : (i) + ((j)+(k))*stride)

template<typename Scalar, typename Packet>
void compare(const Packet& a, const Packet& b)
{
    int pktsz = internal::packet_traits<Scalar>::size;
    Scalar *buffA = new Scalar[pktsz];
    Scalar *buffB = new Scalar[pktsz];

    internal::pstoreu<Scalar, Packet>(buffA, a);
    internal::pstoreu<Scalar, Packet>(buffB, b);

  // [VERIFICATION] Report one result per packet across different SIMD widths.
  bool same = true;
  for (int i = 0; i < pktsz; ++i) same &= (buffA[i] == buffB[i]);
#line 35 "upstream/test/blasutil.cpp"
  VERIFY(same);
#line 37 "upstream/test/blasutil.cpp"

    delete[] buffA;
    delete[] buffB;
}

template<typename Scalar, int StorageOrder, int n>
struct PacketBlockSet
{
    typedef typename internal::packet_traits<Scalar>::type Packet;

    void setPacketBlock(internal::PacketBlock<Packet,n>& block, Scalar value)
    {
        for(int idx = 0; idx < n; idx++)
        {
            block.packet[idx] = internal::pset1<Packet>(value);
        }
    }

    void comparePacketBlock(Scalar *data, int i, int j, int stride, internal::PacketBlock<Packet, n>& block)
    {
        for(int idx = 0; idx < n; idx++)
        {
            Packet line = internal::ploadu<Packet>(data + SCATTER(i,j,idx));
            compare<Scalar, Packet>(block.packet[idx], line);
        }
    }
};

template<typename Scalar, int StorageOrder, int BlockSize>
void run_bdmp_spec_1()
{
    typedef internal::blas_data_mapper<Scalar, int, StorageOrder> BlasDataMapper;
    int packetSize = internal::packet_traits<Scalar>::size;
    int minSize = std::max<int>(packetSize, BlockSize);
    typedef typename internal::packet_traits<Scalar>::type Packet;

  int szm = 7, szn = 8;
  static_assert(internal::packet_traits<Scalar>::size <= BlockSize, "packet larger than test block");
#line 74 "upstream/test/blasutil.cpp"
    int stride = StorageOrder == RowMajor ? szn : szm;
    Scalar *d = new Scalar[szn*szm];

    // Initializing with random entries
    for(int i = 0; i < szm*szn; i++)
    {
        d[i] = internal::random<Scalar>(static_cast<Scalar>(3), static_cast<Scalar>(10));
    }

    BlasDataMapper bdm(d, stride);

    // Testing operator()
    for(int i = 0; i < szm; i++)
    {
        for(int j = 0; j < szn; j++)
        {
            VERIFY_IS_EQUAL(d[GET(i,j)], bdm(i,j));
        }
    }

    // Testing getSubMapper and getLinearMapper
  int i0 = 2, j0 = 3;
#line 97 "upstream/test/blasutil.cpp"
    for(int i = i0; i < szm; i++)
    {
        for(int j = j0; j < szn; j++)
        {
            const BlasDataMapper& bdmSM = bdm.getSubMapper(i0,j0);
            const internal::BlasLinearMapper<Scalar, int, 0>& bdmLM = bdm.getLinearMapper(i0,j0);

            Scalar v = bdmSM(i - i0, j - j0);
            Scalar vd = d[GET(i,j)];
            VERIFY_IS_EQUAL(vd, v);
            VERIFY_IS_EQUAL(vd, bdmLM(GET(i-i0, j-j0)));
        }
    }

    // Testing loadPacket
    for(int i = 0; i < szm - minSize; i++)
    {
        for(int j = 0; j < szn - minSize; j++)
        {
            Packet pktBDM = bdm.template loadPacket<Packet>(i,j);
            Packet pktD = internal::ploadu<Packet>(d + GET(i,j));

            compare<Scalar, Packet>(pktBDM, pktD);
        }
    }

    // Testing gatherPacket
    Scalar *buff = new Scalar[packetSize];
    for(int i = 0; i < szm - minSize; i++)
    {
        for(int j = 0; j < szn - minSize; j++)
        {
            Packet p = bdm.template gatherPacket<Packet>(i,j);
            internal::pstoreu<Scalar, Packet>(buff, p);

            bool same = true;
            for(int k = 0; k < packetSize; k++) same &= (d[SCATTER(i,j,k)] == buff[k]);
#line 134 "upstream/test/blasutil.cpp"
            VERIFY(same);
#line 136 "upstream/test/blasutil.cpp"

        }
    }
    delete[] buff;

    // Testing scatterPacket
    for(int i = 0; i < szm - minSize; i++)
    {
        for(int j = 0; j < szn - minSize; j++)
        {
            Packet p = internal::pset1<Packet>(static_cast<Scalar>(1));
            bdm.template scatterPacket<Packet>(i,j,p);
            bool same = true;
            for(int k = 0; k < packetSize; k++) same &= (d[SCATTER(i,j,k)] == static_cast<Scalar>(1));
#line 150 "upstream/test/blasutil.cpp"
            VERIFY(same);
#line 152 "upstream/test/blasutil.cpp"
        }
    }

    //Testing storePacketBlock
    internal::PacketBlock<Packet, BlockSize> block;

    PacketBlockSet<Scalar, StorageOrder, BlockSize> pbs;
    pbs.setPacketBlock(block, static_cast<Scalar>(2));

    for(int i = 0; i < szm - minSize; i++)
    {
        for(int j = 0; j < szn - minSize; j++)
        {
            bdm.template storePacketBlock<Packet, BlockSize>(i, j, block);

            pbs.comparePacketBlock(d, i, j, stride, block);
        }
    }

    delete[] d;
}

#line 1 "test_blasutil_modi.cpp (strided_packet_mapper)"
// [VERIFICATION] Adapt the upstream mapper checks to an inner increment
// of two. Check every output position, including the untouched gaps.
static void strided_packet_mapper() {
    using Packet = internal::Packet4f;
    using Mapper = internal::blas_data_mapper<float, int, ColMajor, Unaligned, 2>;
    EIGEN_ALIGN_MAX float data[16], loaded[4];
    for (int i=0; i<16; ++i) data[i] = float(i+1);
    Mapper mapper(data, 8, 2);
    internal::pstore(loaded, mapper.loadPacket<Packet>(0,1));
#line 35 "upstream/test/blasutil.cpp"
    VERIFY(loaded[0]==9 && loaded[1]==11 && loaded[2]==13 && loaded[3]==15);
    internal::PacketBlock<Packet, 2> block;
    block.packet[0] = internal::pset1<Packet>(-1.f);
    block.packet[1] = internal::pset1<Packet>(-2.f);
    mapper.storePacketBlock<Packet, 2>(0,0,block);
    bool preserved = true;
    for (int i=0; i<16; ++i)
        preserved &= data[i] == (i%2 ? float(i+1) : (i<8 ? -1.f : -2.f));
#line 90 "upstream/test/blasutil.cpp"
    VERIFY(preserved);
}

#line 1 "test_blasutil_modi.cpp (vector_mapper_offsets)"
// [VERIFICATION] Compare scalar and packet offsets against the original linear buffer.
static void vector_mapper_offsets() {
    using P = internal::Packet4f;
    using Mapper = internal::blas_data_mapper<float,int,ColMajor,Unaligned,1>;
    alignas(16) float data[16], out[4];
    for (int i=0; i<16; ++i) data[i] = float(i+eigen_test::repeat);
    Mapper full(data,8), offset(data+1,8);
    const auto v = full.getVectorMapper(0,1);
#line 101 "upstream/test/blasutil.cpp"
    VERIFY(v(0)==data[8] && v(5)==data[13]);
#line 102 "upstream/test/blasutil.cpp"
    VERIFY(v.aligned<P>(0) && !v.aligned<P>(1));
    internal::pstore(out,v.load<P,Aligned>(0));
#line 116 "upstream/test/blasutil.cpp"
    VERIFY(std::equal(out,out+4,data+8));
    internal::pstore(out,v.load<P,Unaligned>(1));
#line 117 "upstream/test/blasutil.cpp"
    VERIFY(std::equal(out,out+4,data+9));
#line 105 "upstream/test/blasutil.cpp"
    VERIFY(full.firstAligned(8)==0 && offset.firstAligned(8)==3);
    internal::blas_data_mapper<float,int,ColMajor,Unaligned,2> every_other(data,8,2);
    internal::pstore(out,every_other.load<P,Unaligned>(0,1));
#line 119 "upstream/test/blasutil.cpp"
    VERIFY(out[0]==data[8] && out[1]==data[10] && out[2]==data[12] && out[3]==data[14]);
}

#line 1 "test_blasutil_modi.cpp (driver)"
// [VERIFICATION] Register the selected original cases with the shared logger.
int main() {
    return eigen_test::run_repeated([] {
        eigen_test::run("float_RowMajor", [&] { run_bdmp_spec_1<float, RowMajor, 4>(); });
        eigen_test::run("float_ColMajor", [&] { run_bdmp_spec_1<float, ColMajor, 4>(); });
        eigen_test::run("double_RowMajor", [&] { run_bdmp_spec_1<double, RowMajor, 4>(); });
        eigen_test::run("double_ColMajor", [&] { run_bdmp_spec_1<double, ColMajor, 4>(); });
        eigen_test::run("strided_packet_mapper", [] { strided_packet_mapper(); });
        eigen_test::run("vector_mapper_offsets", [] { vector_mapper_offsets(); });
    });
}
