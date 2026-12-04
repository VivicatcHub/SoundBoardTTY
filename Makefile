CC	=	gcc

PREFIX	?=	/usr/local
BIN_DIR	=	$(PREFIX)/bin
BIN_NAME	=	sbtty

SRCS	=	$(wildcard src/*.c)

OBJS	=	$(SRCS:%.c=%.o)

CFLAGS	=	-I./include/
CFLAGS	+=	-Wall
CFLAGS	+=	-Wextra
CFLAGS	+=	-Wpedantic

LDLIBS	=	-lncursesw -lmpv

ifeq ($(ENV), dev)
	CFLAGS	+=	-g3
else
	CFLAGS	+=	-O2
endif

all:	$(BIN_NAME)

$(BIN_NAME):	$(OBJS)
	$(CC) $(OBJS) -o $(BIN_NAME) $(LDFLAGS) $(LDLIBS)

clean:
	rm -f src/*.o

fclean:	clean
	rm -f $(BIN_NAME)

re:	fclean all

## -- INSTALL -- ##
dependencies:
	./dependencies.sh

install:	all
	install -Dm 755 $(BIN_NAME) $(DESTDIR)$(BIN_DIR)/$(BIN_NAME)

uninstall:
	rm -f $(DESTDIR)$(BIN_DIR)/$(BIN_NAME)

## -- DEV -- ##
# Needs clang-format and mango (Epitech coding style checker).
coding-style:	fclean
	@command -v clang-format >/dev/null || \
		{ echo "coding-style: clang-format is required"; exit 1; }
	@command -v mango >/dev/null || \
		{ echo "coding-style: mango is required"; exit 1; }
	./format.sh include/header.h
	mango

github:
	git remote get-url origin |	\
	sed 's/git@github.com:/https:\/\/github.com\//' |	\
	xargs xdg-open

.PHONY: all clean fclean re	\
		install uninstall dependencies \
		coding-style github
