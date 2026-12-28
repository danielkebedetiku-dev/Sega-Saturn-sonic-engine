#ifndef FUSION_TYPES_H
#define FUSION_TYPES_H

#ifndef JO_COMPILE_WITH_3D_SUPPORT
#define JO_COMPILE_WITH_3D_SUPPORT
#endif

#include <jo/jo.h>

/* Använd Jo Engines garanterade 16.16 fastpunkts- och vinkeltyper */
typedef jo_fixed FIXED;
typedef short ANGLE;

/* Saturn 16.16 fastpunktsmatematik */
#define FX_SHIFT        16
#define INT_TO_FX(x)    ((FIXED)((x) * 65536))
#define FLOAT_TO_FX(x)  ((FIXED)((x) * 65536.0f))
#define FX_MUL(a, b)    jo_fixed_mult((a), (b))
#define FX_DIV(a, b)    jo_fixed_div((a), (b))

/* Brygga mellan SGL-makron och Jo Engines inbyggda 3D/matte-funktioner */
#ifndef DEGtoANG
#define DEGtoANG(d)         jo_DEGtoANG(d)
#endif
#ifndef slSin
#define slSin(a)            jo_sin(a)
#endif
#ifndef slCos
#define slCos(a)            jo_cos(a)
#endif
#ifndef slTranslate
#define slTranslate(x,y,z)  jo_3d_translate_matrix_fixed((x), (y), (z))
#endif
#ifndef slRotX
#define slRotX(a)           jo_3d_rotate_matrix((a), 0, 0)
#endif
#ifndef slRotY
#define slRotY(a)           jo_3d_rotate_matrix(0, (a), 0)
#endif
#ifndef slRotZ
#define slRotZ(a)           jo_3d_rotate_matrix(0, 0, (a))
#endif

typedef struct {
    FIXED x;
    FIXED y;
    FIXED z;
} FusionVec3;

typedef enum {
    MODE_3D_OPEN = 0,       /* Sonic R + Z-Treme fri 3D-rörelse */
    MODE_XTREME_GRAVITY,    /* Sonic X-treme World Rotation (väggar/loopar) */
    MODE_3DBLAST_SPECIAL    /* Sonic 3D Blast VDP2-horisont + VDP1-bana */
} EngineMode;

typedef struct {
    FusionVec3 pos;         /* Position i 3D-världen */
    FusionVec3 vel;         /* Hastighetsvektor (från Sonic R physics) */
    FusionVec3 up_dir;      /* Gravitationsnormal (0, 1, 0) eller roterad (X-treme) */
    ANGLE yaw;              /* Horisontell vinkel */
    ANGLE pitch;            /* Marklutning (från Sonic R ground_collision) */
    ANGLE roll;             /* Kamerarullning (från X-treme) */
    FIXED ground_speed;     /* Fart längs marken */
    FIXED top_speed;
    FIXED accel;
    FIXED friction;
    bool grounded;
    bool spinning;
    EngineMode mode;
} FusionPlayer;

#endif
