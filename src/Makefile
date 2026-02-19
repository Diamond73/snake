all: install
install:
	cd brick_game && make snake_gui
	cd brick_game && make snake_terminal
	cd brick_game && make tetris_gui
	cd brick_game && make tetris_terminal

	mkdir -p install 
	mkdir -p install/snake_gui
	mkdir -p install/snake_terminal
	mkdir -p install/tetris_gui
	mkdir -p install/tetris_terminal

	cp brick_game/snake_gui/Game install/snake_gui/Game
	cp brick_game/snake_terminal/Game install/snake_terminal/Game
	cp brick_game/tetris_gui/Game install/tetris_gui/Game
	cp brick_game/tetris_terminal/Game install/tetris_terminal/Game

uninstall:
	rm -rf install	

test:
	cd brick_game && make snake_test
	cd brick_game && make tetris_test

	mkdir -p test
	mkdir -p test/snake
	mkdir -p test/tetris

	cp brick_game/snake_test/Game test/snake/
	cp brick_game/tetris_test/Game test/tetris/

	cd test/snake && ./Game
	cd test/tetris && ./Game

clean: uninstall
	cd brick_game && make clean_test
	cd brick_game && make clean
	rm -rf test
dvi:
	cd brick_game && make dvi

dist:
	cd brick_game && make dist


.PHONY: install test