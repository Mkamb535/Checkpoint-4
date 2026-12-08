# Makefile for COMP 2659 Checkpoint 4 (Shooter)
#
#   make                  builds all five programs
#   make shooter.tos	  builds the complete game
#	make test_in.tos	  keyboard input tests
#   make test_mod.tos     model and event tests (printf output)
#   make test_ren.tos     render test (draws on the Atari screen)
#   make test_ras.tos     raster library tests
#
# The raster module has no assembly file yet.  When rast_asm.s exists:
#   add rast_asm.o to the raster object lists below and add the rule
#       rast_asm.o: rast_asm.s
#       <tab>gen -D -L2 rast_asm.s
#   and remove any C routine it replaces (no duplicate definitions).

all: shooter.tos test_mod.tos test_ren.tos test_ras.tos test_in.tos test_psg.tos test_mus.tos test_eff.tos

# ---- main game ----

shooter.tos: shooter.o input.o renderer.o raster.o font.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o psg.o music.o effects.o menu.o
	cc68x -g shooter.o input.o renderer.o raster.o font.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o psg.o music.o effects.o menu.o -o shooter.tos

shooter.o: shooter.c input.h renderer.h raster.h model.h asynch.h synch.h types.h consts.h ship.h shot.h asteroid.h score.h bool.h psg.h music.h effects.h menu.h
	cc68x -g -c shooter.c

test_in.tos: test_in.o input.o
	cc68x -g test_in.o input.o -o test_in.tos

test_mod.tos: test_mod.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o effects.o psg.o
	cc68x -g test_mod.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o effects.o psg.o -o test_mod.tos

test_ren.tos: test_ren.o renderer.o raster.o font.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o effects.o psg.o
	cc68x -g test_ren.o renderer.o raster.o font.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o effects.o psg.o -o test_ren.tos

test_ras.tos: test_ras.o raster.o font.o
	cc68x -g test_ras.o raster.o font.o -o test_ras.tos

# ---- model, object and event modules ----

ship.o: ship.c ship.h types.h consts.h
	cc68x -g -c ship.c

shot.o: shot.c shot.h ship.h asteroid.h types.h bool.h consts.h
	cc68x -g -c shot.c

asteroid.o: asteroid.c asteroid.h types.h bool.h consts.h
	cc68x -g -c asteroid.c

score.o: score.c score.h types.h consts.h
	cc68x -g -c score.c

model.o: model.c model.h ship.h shot.h asteroid.h score.h types.h bool.h consts.h
	cc68x -g -c model.c

asynch.o: asynch.c asynch.h model.h consts.h ship.h shot.h asteroid.h score.h types.h bool.h effects.h
	cc68x -g -c asynch.c

synch.o: synch.c synch.h cond.h model.h consts.h ship.h shot.h asteroid.h score.h types.h bool.h
	cc68x -g -c synch.c

cond.o: cond.c cond.h model.h consts.h ship.h shot.h asteroid.h score.h types.h bool.h effects.h
	cc68x -g -c cond.c

# ---- renderer ----

renderer.o: renderer.c renderer.h raster.h model.h types.h consts.h font.h ship.h shot.h asteroid.h score.h bool.h
	cc68x -g -c renderer.c

# ---- raster module and its font ----

raster.o: raster.c raster.h font.h types.h
	cc68x -g -c raster.c

font.o: font.c font.h types.h
	cc68x -g -c font.c

# ---- test drivers ----

test_mod.o: test_mod.c model.h events.h asynch.h synch.h cond.h consts.h ship.h shot.h asteroid.h score.h types.h bool.h
	cc68x -g -c test_mod.c

test_ren.o: test_ren.c renderer.h raster.h events.h model.h types.h consts.h ship.h shot.h asteroid.h score.h bool.h asynch.h synch.h cond.h
	cc68x -g -c test_ren.c

test_ras.o: test_ras.c raster.h font.h types.h
	cc68x -g -c test_ras.c

# ---- input module ----

input.o: input.c input.h ikbd.h types.h bool.h
	cc68x -g -c input.c

# ---- input test driver ----

test_in.o: test_in.c input.h
	cc68x -g -c test_in.c


psg.o: psg.c psg.h isr.h types.h bool.h
	cc68x -g -c psg.c

music.o: music.c music.h psg.h types.h bool.h
	cc68x -g -c music.c

effects.o: effects.c effects.h psg.h types.h bool.h
	cc68x -g -c effects.c

menu.o: menu.c menu.h raster.h input.h font.h types.h bool.h
	cc68x -g -c menu.c

test_psg.o: test_psg.c psg.h
	cc68x -g -c test_psg.c

test_mus.o: test_mus.c music.h psg.h
	cc68x -g -c test_mus.c

test_eff.o: test_eff.c effects.h psg.h
	cc68x -g -c test_eff.c

test_psg.tos: test_psg.o psg.o
	cc68x -g test_psg.o psg.o -o test_psg.tos

test_mus.tos: test_mus.o music.o psg.o
	cc68x -g test_mus.o music.o psg.o -o test_mus.tos

test_eff.tos: test_eff.o effects.o psg.o
	cc68x -g test_eff.o effects.o psg.o -o test_eff.tos

video.o: video.s
	gen -L2 -D video.s

test_vid.o: test_vid.c raster.h types.h
	cc68x -g -c test_vid.c

test_vid.tos: test_vid.o raster.o font.o video.o
	cc68x -g test_vid.o raster.o font.o video.o -o test_vid.tos

isr.o: isr.c isr.h types.h
	cc68x -g -c isr.c

intr.o: intr.s
	gen -L2 -D intr.s

vbl.o: vbl.c vbl.h isr.h types.h bool.h
	cc68x -g -c vbl.c

vbl_isr.o: vbl_isr.s
	gen -L2 -D vbl_isr.s

test_vbl.o: test_vbl.c vbl.h types.h bool.h
	cc68x -g -c test_vbl.c

test_vbl.tos: test_vbl.o vbl.o vbl_isr.o isr.o intr.o
	cc68x -g test_vbl.o vbl.o vbl_isr.o isr.o intr.o -o test_vbl.tos

ikbd.o: ikbd.c ikbd.h isr.h types.h bool.h
	cc68x -g -c ikbd.c

ikbd_isr.o: ikbd_isr.s
	gen -L2 -D ikbd_isr.s

test_ikbd.o: test_ikbd.c ikbd.h types.h bool.h
	cc68x -g -c test_ikbd.c

test_ikbd.tos: test_ikbd.o ikbd.o ikbd_isr.o isr.o intr.o
	cc68x -g test_ikbd.o ikbd.o ikbd_isr.o isr.o intr.o -o test_ikbd.tos
