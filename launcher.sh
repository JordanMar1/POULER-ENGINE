#!/bin/sh

NAME="poulerEngine"

do_all() {
	cmake . && make poulerEngine -j
}

do_clean() {
	rm -rf .cache CMakeFiles
}

do_fclean() {
	do_clean
	rm -rf CMakeCache.txt Makefile $NAME binds.cfg cmake_install.cmake *.a _deps *.desktop include/ *.so
	clear
}

do_format() {
    find src -regex '.*\.\(c\|cpp\|h\|hpp\)' | xargs clang-format -i
}

do_check_format() {
    find src -regex '.*\.\(c\|cpp\|h\|hpp\)' | xargs clang-format --dry-run --Werror
}

do_re() {
	do_fclean
	do_all
}

do_cppcheck() {
    cppcheck --enable=warning,performance,portability \
      --suppress=missingIncludeSystem \
      $INCLUDES \
      src/
}

do_desktopapp() {
    echo "#!/usr/bin/env xdg-open" > pouler-or-not.desktop
    echo "[Desktop Entry]" >> pouler-or-not.desktop
    echo "Name=POULER OR NOT" >> pouler-or-not.desktop
    echo -n "Exec=" >> pouler-or-not.desktop && pwd | tr -d '\n' >> pouler-or-not.desktop && echo "/poulerEngine" >> pouler-or-not.desktop
    echo -n "Path=" >> pouler-or-not.desktop && pwd >> pouler-or-not.desktop
    echo -n "Icon=" >> pouler-or-not.desktop && pwd | tr -d '\n' >> pouler-or-not.desktop && echo "/assets/icon.png" >> pouler-or-not.desktop
    echo "Terminal=false" >> pouler-or-not.desktop
    echo "Type=Application" >> pouler-or-not.desktop
    mv pouler-or-not.desktop ~/.local/share/applications

}

case "$1" in
	""|all)
	    do_desktopapp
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
	format)
        do_format
        ;;
	check)
        do_check_format
        do_cppcheck
        ;;
	app)
	    do_desktopapp
		;;
    check-format)
        do_check_format
        ;;
	*)
		echo "Usage: $0 {all|clean|fclean|re}"
		exit 1
		;;
esac
