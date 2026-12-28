# makefile för SonicFusionSaturn (Jo Engine + SGL + Z-Treme + Sonic R)
JO_ENGINE_DIR ?= /tmp/joengine/jo_engine
JO_COMPILE_WITH_3D_SUPPORT = 1
JO_COMPILE_USING_SGL = 1
JO_DEBUG = 1

JO_GLOBAL_DEFINES = -DJO_COMPILE_WITH_3D_SUPPORT -DJO_COMPILE_USING_SGL -Isrc -Ireference/z_treme -Ireference/sonic_r

SRCS = \
	$(JO_ENGINE_DIR)/3d.c \
	src/main.c \
	src/physics/player.c \
	src/camera/camera.c \
	src/render/stage_render.c

COMPILER_DIR = /tmp/joengine/Compiler
include $(COMPILER_DIR)/COMMON/jo_engine_makefile
