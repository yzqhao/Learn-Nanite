#pragma once

#include <util/vec_types.h>

#include "bit_array.h"
#include "hash_table.h"
#include "heap.h"
#include <util/vec_math.h>
#include <vector>
#include <assert.h>
#include <algorithm>
#include "mesh/mesh_util.h"

struct Quadric {
    f64 a2, b2, c2, d2;
    f64 ab, ac, ad;
    f64 bc, bd, cd;
    Quadric() { memset(this, 0, sizeof(f64) * 10); }
    Quadric(dvec3 p0, dvec3 p1, dvec3 p2) {
        dvec3 n = normalize(cross(p1 - p0, p2 - p0));
        auto [a, b, c] = n;
        f64 d = -dot(n, p0);
        a2 = a * a, b2 = b * b, c2 = c * c, d2 = d * d;
        ab = a * b, ac = a * c, ad = a * d;
        bc = b * c, bd = b * d, cd = c * d;
    }
    void add(Quadric b) {
        f64* t1 = (f64*)this;
        f64* t2 = (f64*)&b;
        for (u32 i = 0; i < 10; i++) t1[i] += t2[i];
    }
    bool get(vec3& p) {
        dmat4 m, inv;
        m.set_col(0, { a2,ab,ac,0 });
        m.set_col(1, { ab,b2,bc,0 });
        m.set_col(2, { ac,bc,c2,0 });
        m.set_col(3, { ad,bd,cd,1 });
        if (!invert(m, inv)) return false;
        dvec4 v = inv.col[3];
        p = { (f32)v.x,(f32)v.y,(f32)v.z };
        return true;
    }
    f32 evaluate(vec3 p) {
        f32 res = a2 * p.x * p.x + 2 * ab * p.x * p.y + 2 * ac * p.x * p.z + 2 * ad * p.x
            + b2 * p.y * p.y + 2 * bc * p.y * p.z + 2 * bd * p.y
            + c2 * p.z * p.z + 2 * cd * p.z + d2;
        return res <= 0.f ? 0.f : res;
    }
};

class MeshSimplifier{
    MeshSimplifier* impl;
public:
    MeshSimplifier(){impl=nullptr;}
    MeshSimplifier(vec3* verts,u32 num_vert,u32* indexes,u32 num_index);
    ~MeshSimplifier() {}

    void lock_position(vec3 p);
    void simplify(u32 target_num_tri);

    u32 remainingNumVert() { return remaining_num_vert; }
    u32 remainingNumTri() { return remaining_num_tri; }
    f32 maxError() { return max_error; }

    void set_vert_idx(u32 corner, u32 idx);
    void remove_if_vert_duplicate(u32 corner);
    bool is_tri_duplicate(u32 tri_idx);
    void fixup_tri(u32 tri_idx);
    bool add_edge_ht(vec3& p0, vec3& p1, u32 idx);

    void gather_adj_tris(vec3 p, std::vector<u32>& tris, bool& lock);
    f32 evaluate(vec3 p0, vec3 p1, bool merge);

    void compact();

    void begin_merge(vec3 p);
    void end_merge();
public:

    u32 num_vert;
    u32 num_index;
    u32 num_tri;

    vec3* verts;
    u32* indexes;

    HashTable vert_ht;
    HashTable corner_ht;
    std::vector<u32> vert_refs;
    std::vector<u8> flags;
    BitArray tri_removed;

    enum flag {
        AdjMask = 1,
        LockMask = 2
    };

    std::vector<std::pair<vec3, vec3>> edges;
    HashTable edge0_ht;
    HashTable edge1_ht;
    Heap heap;

    std::vector<u32> move_vert;
    std::vector<u32> move_corner;
    std::vector<u32> move_edge;
    std::vector<u32> reevaluate_edge;

    std::vector<Quadric> tri_quadrics;

    f32 max_error;
    u32 remaining_num_vert;
    u32 remaining_num_tri;
private:
    u32 hash(const vec3& v) {
        union { f32 f; u32 u; } x, y, z;
        x.f = (v.x == 0.f ? 0 : v.x);
        y.f = (v.y == 0.f ? 0 : v.y);
        z.f = (v.z == 0.f ? 0 : v.z);
        return murmur_mix(murmur_add(murmur_add(x.u, y.u), z.u));
    }
};