/*********************************************************************
 * Generated File
 * Input: './base/base/baseMath.h'
 * Date-Time: 24/11/2026 - 02:09
 ********************************************************************/
#ifndef baseMath_header_guard_h
#define baseMath_header_guard_h

#include "base/baseMetagen.h"
#include "base/baseMetagenCommon.gen.h"


typedef union
    {
        f32 v[2];
        struct
        {
            f32 x;
            f32 y;
        };
        struct
        {
            f32 width;
            f32 height;
        };
        struct
        {
            f32 w;
            f32 h;
        };
    } __anonStructUnion8;

typedef struct
        {
            f32 x;
            f32 y;
        } __anonStructUnion9;
global StructTypeMembArray g__anonStructUnion9MembDefsTable;
global StructType g__anonStructUnion9StructInfo;
global TypeInfo g__anonStructUnion9TypeInfo;

typedef struct
        {
            f32 width;
            f32 height;
        } __anonStructUnion10;

typedef struct
        {
            f32 w;
            f32 h;
        } __anonStructUnion11;
global StructTypeMembArray g__anonStructUnion8MembDefsTable;
global StructType g__anonStructUnion8StructInfo;
global TypeInfo g__anonStructUnion8TypeInfo;
global StructTypeMembArray gvec2fMembDefsTable;
global StructType gvec2fStructInfo;
global TypeInfo gvec2fTypeInfo;

typedef union
    {
        i64 v[2];
        struct
        {
            i64 x;
            i64 y;
        };
        struct
        {
            i64 width;
            i64 height;
        };
        struct
        {
            i64 w;
            i64 h;
        };
    } __anonStructUnion12;

typedef struct
        {
            i64 x;
            i64 y;
        } __anonStructUnion13;
global StructTypeMembArray g__anonStructUnion13MembDefsTable;
global StructType g__anonStructUnion13StructInfo;
global TypeInfo g__anonStructUnion13TypeInfo;

typedef struct
        {
            i64 width;
            i64 height;
        } __anonStructUnion14;

typedef struct
        {
            i64 w;
            i64 h;
        } __anonStructUnion15;
global StructTypeMembArray g__anonStructUnion12MembDefsTable;
global StructType g__anonStructUnion12StructInfo;
global TypeInfo g__anonStructUnion12TypeInfo;
global StructTypeMembArray gvec2iMembDefsTable;
global StructType gvec2iStructInfo;
global TypeInfo gvec2iTypeInfo;

typedef union
    {
        f32 v[3];

        struct
        {
            f32 x;
            f32 y;
            f32 z;
        };

        struct
        {
            f32 r;
            f32 g;
            f32 b;
        };

        struct
        {
            vec2f xy;
            f32 _z;
        };
    } __anonStructUnion16;

typedef struct
        {
            f32 x;
            f32 y;
            f32 z;
        } __anonStructUnion17;
global StructTypeMembArray g__anonStructUnion17MembDefsTable;
global StructType g__anonStructUnion17StructInfo;
global TypeInfo g__anonStructUnion17TypeInfo;

typedef struct
        {
            f32 r;
            f32 g;
            f32 b;
        } __anonStructUnion18;

typedef struct
        {
            vec2f xy;
            f32 _z;
        } __anonStructUnion19;
global StructTypeMembArray g__anonStructUnion16MembDefsTable;
global StructType g__anonStructUnion16StructInfo;
global TypeInfo g__anonStructUnion16TypeInfo;
global StructTypeMembArray gvec3fMembDefsTable;
global StructType gvec3fStructInfo;
global TypeInfo gvec3fTypeInfo;

typedef union
    {
        f32 v[4];
        struct
        {
            f32 x;
            f32 y;
            f32 z;
            f32 w;
        };
        struct
        {
            f32 r;
            f32 g;
            f32 b;
            f32 a;
        };
        struct
        {
            vec3f xyz;
            f32 _w;
        };
    } __anonStructUnion20;

typedef struct
        {
            f32 x;
            f32 y;
            f32 z;
            f32 w;
        } __anonStructUnion21;
global StructTypeMembArray g__anonStructUnion21MembDefsTable;
global StructType g__anonStructUnion21StructInfo;
global TypeInfo g__anonStructUnion21TypeInfo;

typedef struct
        {
            f32 r;
            f32 g;
            f32 b;
            f32 a;
        } __anonStructUnion22;

typedef struct
        {
            vec3f xyz;
            f32 _w;
        } __anonStructUnion23;
global StructTypeMembArray g__anonStructUnion20MembDefsTable;
global StructType g__anonStructUnion20StructInfo;
global TypeInfo g__anonStructUnion20TypeInfo;
global StructTypeMembArray gvec4fMembDefsTable;
global StructType gvec4fStructInfo;
global TypeInfo gvec4fTypeInfo;

typedef union
    {
        f32 elems[4];
        vec4f v;
        struct
        {
            f32 x;
            f32 y;
            f32 z;
            metagen_default("1.0")
            f32 w;
        };
        struct
        {
            vec3f xyz;
            f32 _w;
        };
    } __anonStructUnion24;

typedef struct
        {
            f32 x;
            f32 y;
            f32 z;
            metagen_default("1.0")
            f32 w;
        } __anonStructUnion25;
global StructTypeMembArray g__anonStructUnion25MembDefsTable;
global StructType g__anonStructUnion25StructInfo;
global TypeInfo g__anonStructUnion25TypeInfo;

typedef struct
        {
            vec3f xyz;
            f32 _w;
        } __anonStructUnion26;
global StructTypeMembArray g__anonStructUnion24MembDefsTable;
global StructType g__anonStructUnion24StructInfo;
global TypeInfo g__anonStructUnion24TypeInfo;
global StructTypeMembArray gquatfMembDefsTable;
global StructType gquatfStructInfo;
global TypeInfo gquatfTypeInfo;

typedef union
    {
        metagen_default("[{x=1, y=0, z=0}, {x=0, y=1, z=0}, {x=0, y=0, z=1}]")
        vec3f v[3];
        f32 m[3 * 3];
        f32 rows[3][3];
        struct
        {
            f32 m00, m01, m02;
            f32 m10, m11, m12;
            f32 m20, m21, m22;
        };
    } __anonStructUnion27;

typedef struct
        {
            f32 m00, m01, m02;
            f32 m10, m11, m12;
            f32 m20, m21, m22;
        } __anonStructUnion28;
global StructTypeMembArray g__anonStructUnion28MembDefsTable;
global StructType g__anonStructUnion28StructInfo;
global TypeInfo g__anonStructUnion28TypeInfo;
global StructTypeMembArray g__anonStructUnion27MembDefsTable;
global StructType g__anonStructUnion27StructInfo;
global TypeInfo g__anonStructUnion27TypeInfo;
global StructTypeMembArray gmat3fMembDefsTable;
global StructType gmat3fStructInfo;
global TypeInfo gmat3fTypeInfo;

typedef union
    {
        struct
        {
            vec3f start;
            vec3f end;
        };

        struct
        {
            vec3f min;
            vec3f max;
        };

        struct
        {
            f32 x0;
            f32 y0;
            f32 z0;
            f32 x1;
            f32 y1;
            f32 z1;
        };
    } __anonStructUnion29;

typedef struct
        {
            vec3f start;
            vec3f end;
        } __anonStructUnion30;
global StructTypeMembArray g__anonStructUnion30MembDefsTable;
global StructType g__anonStructUnion30StructInfo;
global TypeInfo g__anonStructUnion30TypeInfo;

typedef struct
        {
            vec3f min;
            vec3f max;
        } __anonStructUnion31;
global StructTypeMembArray g__anonStructUnion31MembDefsTable;
global StructType g__anonStructUnion31StructInfo;
global TypeInfo g__anonStructUnion31TypeInfo;

typedef struct
        {
            f32 x0;
            f32 y0;
            f32 z0;
            f32 x1;
            f32 y1;
            f32 z1;
        } __anonStructUnion32;
global StructTypeMembArray g__anonStructUnion32MembDefsTable;
global StructType g__anonStructUnion32StructInfo;
global TypeInfo g__anonStructUnion32TypeInfo;
global StructTypeMembArray g__anonStructUnion29MembDefsTable;
global StructType g__anonStructUnion29StructInfo;
global TypeInfo g__anonStructUnion29TypeInfo;
global StructTypeMembArray grange3fMembDefsTable;
global StructType grange3fStructInfo;
global TypeInfo grange3fTypeInfo;


#endif
