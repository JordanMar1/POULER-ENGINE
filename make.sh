#!/bin/sh

NAME="poulerEngine"

do_all() {
	cmake . && make
}

do_clean() {
	rm -rf .cache CMakeFiles
}

do_fclean() {
	do_clean
	rm -f CMakeCache.txt Makefile $NAME binds.cfg cmake_install.cmake
	clear
}

do_re() {
	do_fclean
	do_all
}

case "$1" in
	""|all)
		do_all
		;;
	clean)
		do_clean
		;;
	fclean)
		do_fclean
		;;
	re)
		do_re
		;;
	*)
		echo "Usage: $0 {all|clean|fclean|re}"
		exit 1
		;;
esac
