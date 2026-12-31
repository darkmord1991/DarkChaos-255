/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "DetourAlloc.h"
#include "DetourNavMesh.h"
#include "DetourNavMeshBuilder.h"
#include "DetourNavMeshQuery.h"
#include "gtest/gtest.h"
#include <array>
#include <cfloat>
#include <memory>

namespace
{
    constexpr int NVP = 3;
    constexpr int MAX_PATH = 16;
    constexpr unsigned short NO_NEIGHBOUR = 0xffff;

    struct MeshDeleter
    {
        void operator()(dtNavMesh* mesh) const { dtFreeNavMesh(mesh); }
        void operator()(dtNavMeshQuery* query) const { dtFreeNavMeshQuery(query); }
    };

    // Two triangles, each with three corners and three neighbours (nvp = 3), cell size 1.
    template <std::size_t VertCount>
    std::unique_ptr<dtNavMesh, MeshDeleter> BuildMesh(std::array<unsigned short, VertCount> const& verts,
        std::array<unsigned short, 2 * 2 * NVP> const& polys)
    {
        std::array<unsigned short, 2> const flags{ 1, 1 };
        std::array<unsigned char, 2> const areas{ 1, 1 };

        dtNavMeshCreateParams params{};
        params.verts = verts.data();
        params.vertCount = static_cast<int>(VertCount / 3);
        params.polys = polys.data();
        params.polyFlags = flags.data();
        params.polyAreas = areas.data();
        params.polyCount = 2;
        params.nvp = NVP;
        params.bmax[0] = 10.0f;
        params.bmax[1] = 10.0f;
        params.bmax[2] = 10.0f;
        params.walkableHeight = 2.0f;
        params.walkableRadius = 0.5f;
        params.walkableClimb = 1.0f;
        params.cs = 1.0f;
        params.ch = 1.0f;

        unsigned char* data = nullptr;
        int size = 0;
        if (!dtCreateNavMeshData(&params, &data, &size))
            return nullptr;

        std::unique_ptr<dtNavMesh, MeshDeleter> mesh(dtAllocNavMesh());
        if (dtStatusFailed(mesh->init(data, size, DT_TILE_FREE_DATA)))
        {
            dtFree(data);
            return nullptr;
        }

        return mesh;
    }

    struct RayResult
    {
        dtStatus Status = DT_FAILURE;
        float T = 0.0f;
        int PathCount = 0;
        std::array<dtPolyRef, MAX_PATH> Path{};
    };

    RayResult Cast(dtNavMesh const* mesh, std::array<float, 3> const& from, std::array<float, 3> const& to)
    {
        std::unique_ptr<dtNavMeshQuery, MeshDeleter> query(dtAllocNavMeshQuery());
        query->init(mesh, 64);

        dtQueryFilter filter;
        std::array<float, 3> normal{};
        RayResult result;
        dtPolyRef const start = mesh->getPolyRefBase(mesh->getTile(0));
        result.Status = query->raycast(start, from.data(), to.data(), &filter, &result.T, normal.data(),
            result.Path.data(), &result.PathCount, MAX_PATH);
        return result;
    }
}

// The path mesh of map 1220 has pairs of triangles without an area that share all three edges. A ray across them went
// from one to the other for ever and stopped the server (2026-12-31). Without the repair this test never ends.
TEST(DetourRaycastTest, EndsOnTrianglesThatLeadToEachOther)
{
    // Three corners in one line, once in each direction.
    std::array<unsigned short, 9> const verts{ 0, 0, 3, 3, 0, 0, 2, 0, 1 };
    std::array<unsigned short, 12> const polys{ 0, 1, 2, 1, 1, 1, 2, 1, 0, 0, 0, 0 };

    auto const mesh = BuildMesh(verts, polys);
    ASSERT_TRUE(mesh);

    RayResult const result = Cast(mesh.get(), { 3.0f, 0.0f, 3.0f }, { 0.0f, 0.0f, 0.0f });
    EXPECT_TRUE(dtStatusSucceed(result.Status));
    EXPECT_FALSE(dtStatusDetail(result.Status, DT_BUFFER_TOO_SMALL));
    EXPECT_GT(result.PathCount, 0);
    EXPECT_LT(result.PathCount, MAX_PATH);
    EXPECT_NE(result.T, FLT_MAX);
}

TEST(DetourRaycastTest, CrossesOrdinaryTriangles)
{
    // A square of 4 x 4, cut along its diagonal.
    std::array<unsigned short, 12> const verts{ 0, 0, 0, 0, 0, 4, 4, 0, 4, 4, 0, 0 };
    std::array<unsigned short, 12> const polys{ 0, 1, 2, NO_NEIGHBOUR, NO_NEIGHBOUR, 1,
        0, 2, 3, 0, NO_NEIGHBOUR, NO_NEIGHBOUR };

    auto const mesh = BuildMesh(verts, polys);
    ASSERT_TRUE(mesh);

    RayResult const inside = Cast(mesh.get(), { 1.0f, 0.0f, 3.0f }, { 3.0f, 0.0f, 1.0f });
    EXPECT_TRUE(dtStatusSucceed(inside.Status));
    EXPECT_EQ(inside.PathCount, 2);
    EXPECT_EQ(inside.T, FLT_MAX);

    RayResult const wall = Cast(mesh.get(), { 1.0f, 0.0f, 3.0f }, { 5.0f, 0.0f, 1.0f });
    EXPECT_TRUE(dtStatusSucceed(wall.Status));
    EXPECT_EQ(wall.PathCount, 2);
    EXPECT_NEAR(wall.T, 0.75f, 0.001f);
}
