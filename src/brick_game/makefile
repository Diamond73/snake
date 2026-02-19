tetris_gui:
	mkdir -p tetris_gui
	cd tetris_gui && cmake .. -DWITH_GUI=ON -DSNAKE=OFF
	cd tetris_gui && make
tetris_terminal:
	mkdir -p tetris_terminal
	cd tetris_terminal && cmake .. -DWITH_GUI=OFF -DSNAKE=OFF
	cd tetris_terminal && make
snake_gui:
	mkdir -p snake_gui
	cd snake_gui && cmake .. -DWITH_GUI=ON -DSNAKE=ON
	cd snake_gui && make

snake_terminal:
	mkdir -p snake_terminal
	cd snake_terminal &&  cmake .. -DWITH_GUI=OFF -DSNAKE=ON
	cd snake_terminal && make

snake_test:
	mkdir -p snake_test
	cd snake_test &&  cmake .. -DWITH_GUI=OFF -DSNAKE=ON -DTEST=ON
	cd snake_test && make
	
tetris_test:
	mkdir -p tetris_test
	cd tetris_test &&  cmake .. -DWITH_GUI=OFF -DSNAKE=OFF -DTEST=ON
	cd tetris_test && make


dvi:
	doxygen Doxyfile
	cd latex && \
	$(MAKE) && \
	dvips refman.dvi && \
	ps2pdf refman.ps && \
	xdg-open refman.pdf 

dist:
	mkdir -p ../TOG
	cp -r game snake specification tetris ../GUI makefile CMakeLists.txt Doxyfile Doxyfile.bak high_score.txt snake.txt ../TOG
	tar -czf ../TOG.tar.gz ../TOG
	rm -rf ../TOG

clean: 
	rm -rf snake_gui
	rm -rf snake_terminal
	rm -rf tetris_gui
	rm -rf tetris_terminal
clean_test:
	rm -rf snake_test
	rm -rf tetris_test

.PHONY: snake_gui snake_terminal tetris_gui tetris_terminal 