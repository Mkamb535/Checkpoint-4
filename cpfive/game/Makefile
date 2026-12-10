# Makefile for COMP 2659 Checkpoint 5 (Shooter)
#
# Team: Ranvir Gill, Nehaal Irtija, Manjot Kambo
#
# make                 - builds game and all tests
# make shooter.tos     - builds complete game

all: shooter.tos test_mod.tos test_ren.tos test_ras.tos test_in.tos test_psg.tos test_mus.tos test_eff.tos test_vid.tos test_vbl.tos test_ikb.tos

# ---- main game ----

shooter.tos: shooter.o input.o renderer.o raster.o font.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o psg.o music.o effects.o menu.o video.o isr.o intr.o vbl.o vbl_isr.o ikbd.o ikbd_isr.o
	cc68x -g shooter.o input.o renderer.o raster.o font.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o psg.o music.o effects.o menu.o video.o isr.o intr.o vbl.o vbl_isr.o ikbd.o ikbd_isr.o -o shooter.tos

shooter.o: shooter.c input.h renderer.h raster.h model.h asynch.h synch.h types.h consts.h ship.h shot.h asteroid.h score.h bool.h psg.h music.h effects.h menu.h isr.h vbl.h ikbd.h
	cc68x -g -c shooter.c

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

# ---- renderer and raster library ----

renderer.o: renderer.c renderer.h raster.h model.h types.h consts.h font.h ship.h shot.h asteroid.h score.h bool.h
	cc68x -g -c renderer.c

raster.o: raster.c raster.h font.h types.h bool.h isr.h
	cc68x -g -c raster.c

font.o: font.c font.h types.h
	cc68x -g -c font.c

video.o: video.s
	gen -L2 -D video.s

# ---- interrupt utilities ----

isr.o: isr.c isr.h types.h
	cc68x -g -c isr.c

intr.o: intr.s
	gen -L2 -D intr.s

# ---- VBL interrupt ----

vbl.o: vbl.c vbl.h isr.h types.h bool.h
	cc68x -g -c vbl.c

vbl_isr.o: vbl_isr.s
	gen -L2 -D vbl_isr.s

# ---- IKBD interrupt and input ----

ikbd.o: ikbd.c ikbd.h isr.h types.h bool.h
	cc68x -g -c ikbd.c

ikbd_isr.o: ikbd_isr.s
	gen -L2 -D ikbd_isr.s

input.o: input.c input.h ikbd.h types.h bool.h
	cc68x -g -c input.c

# ---- sound modules ----

psg.o: psg.c psg.h isr.h types.h bool.h
	cc68x -g -c psg.c

music.o: music.c music.h psg.h types.h bool.h
	cc68x -g -c music.c

effects.o: effects.c effects.h psg.h types.h bool.h
	cc68x -g -c effects.c

# ---- mouse-driven menu ----

menu.o: menu.c menu.h raster.h input.h font.h ikbd.h vbl.h isr.h types.h bool.h
	cc68x -g -c menu.c

# ---- model test ----

test_mod.o: test_mod.c model.h events.h asynch.h synch.h cond.h consts.h ship.h shot.h asteroid.h score.h types.h bool.h
	cc68x -g -c test_mod.c

test_mod.tos: test_mod.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o effects.o psg.o intr.o
	cc68x -g test_mod.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o effects.o psg.o intr.o -o test_mod.tos

# ---- renderer test ----

test_ren.o: test_ren.c renderer.h raster.h events.h model.h types.h consts.h ship.h shot.h asteroid.h score.h bool.h asynch.h synch.h cond.h
	cc68x -g -c test_ren.c

test_ren.tos: test_ren.o renderer.o raster.o font.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o effects.o psg.o video.o intr.o
	cc68x -g test_ren.o renderer.o raster.o font.o ship.o shot.o asteroid.o score.o model.o asynch.o synch.o cond.o effects.o psg.o video.o intr.o -o test_ren.tos

# ---- raster test ----

test_ras.o: test_ras.c raster.h font.h types.h
	cc68x -g -c test_ras.c

test_ras.tos: test_ras.o raster.o font.o video.o intr.o
	cc68x -g test_ras.o raster.o font.o video.o intr.o -o test_ras.tos

# ---- keyboard input test ----

test_in.o: test_in.c input.h ikbd.h
	cc68x -g -c test_in.c

test_in.tos: test_in.o input.o ikbd.o ikbd_isr.o isr.o intr.o
	cc68x -g test_in.o input.o ikbd.o ikbd_isr.o isr.o intr.o -o test_in.tos

# ---- PSG test ----

test_psg.o: test_psg.c psg.h
	cc68x -g -c test_psg.c

test_psg.tos: test_psg.o psg.o intr.o
	cc68x -g test_psg.o psg.o intr.o -o test_psg.tos

# ---- music test ----

test_mus.o: test_mus.c music.h psg.h vbl.h ikbd.h
	cc68x -g -c test_mus.c

test_mus.tos: test_mus.o music.o psg.o intr.o isr.o vbl.o vbl_isr.o ikbd.o ikbd_isr.o
	cc68x -g test_mus.o music.o psg.o intr.o isr.o vbl.o vbl_isr.o ikbd.o ikbd_isr.o -o test_mus.tos

# ---- sound effects test ----

test_eff.o: test_eff.c effects.h psg.h
	cc68x -g -c test_eff.c

test_eff.tos: test_eff.o effects.o psg.o intr.o
	cc68x -g test_eff.o effects.o psg.o intr.o -o test_eff.tos

# ---- video base test ----

test_vid.o: test_vid.c raster.h vbl.h ikbd.h isr.h types.h
	cc68x -g -c test_vid.c

test_vid.tos: test_vid.o raster.o font.o video.o vbl.o vbl_isr.o ikbd.o ikbd_isr.o isr.o intr.o
	cc68x -g test_vid.o raster.o font.o video.o vbl.o vbl_isr.o ikbd.o ikbd_isr.o isr.o intr.o -o test_vid.tos

# ---- VBL interrupt test ----

test_vbl.o: test_vbl.c vbl.h types.h bool.h
	cc68x -g -c test_vbl.c

test_vbl.tos: test_vbl.o vbl.o vbl_isr.o isr.o intr.o
	cc68x -g test_vbl.o vbl.o vbl_isr.o isr.o intr.o -o test_vbl.tos

# ---- IKBD interrupt test ----

test_ikb.o: test_ikb.c ikbd.h types.h bool.h
	cc68x -g -c test_ikb.c

test_ikb.tos: test_ikb.o ikbd.o ikbd_isr.o isr.o intr.o
	cc68x -g test_ikb.o ikbd.o ikbd_isr.o isr.o intr.o -o test_ikb.tos
