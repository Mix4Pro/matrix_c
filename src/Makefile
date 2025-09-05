# ------------------------- Переменные ------------------------------

CC = gcc

CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11
TEST_FLAGS = -lcheck -lm -lpthread -lrt -lsubunit
GCOV_FLAGS = --coverage -fprofile-arcs -ftest-coverage -lgcov

CODE_SRC = $(wildcard ${CODE_DIR}/*.c)
TEST_SRC = $(wildcard ${TEST_DIR}/*.c)

CODE_DIR = ./core
TEST_DIR = ./tests
GCOV_DIR = ./gcov_tests
GCOV_DIR_FOR_DATA = ${GCOV_DIR}/data


CODE_OBJ_DIR = ./obj/code
TEST_OBJ_DIR = ./obj/tests

CODE_OBJ = $(patsubst ${CODE_DIR}/%.c, ${CODE_OBJ_DIR}/%.o, ${CODE_SRC})
TEST_OBJ = ${TEST_OBJ_DIR}/runner.o

LIB = s21_matrix.a


# --------------------------- Важные таргеты -------------------------------------

all: clean ${LIB}

test: ${TEST_OBJ}

gcov_report: clean ${LIB}
	${CC} ${CODE_SRC} ${TEST_SRC} -o test_runner ${CFLAGS} ${GCOV_FLAGS} ${TEST_FLAGS}
	./test_runner
	lcov -t "reportik" -o coverage.info -c -d .
	genhtml -o gcov_report coverage.info

clean:
	rm -rf ./obj
	rm -rf ${LIB}
	rm -rf gcov_report
	rm -f *.gcda
	rm -f *.gcno
	rm -f coverage.info
	rm -f test_runner

# --------------------------- Дополгительные таргеты ------------------------------------

check:
	clang-format -n ./core/*.c
	clang-format -n ./tests/*.c

fix_style:
	clang-format -i ./core/*.c
	clang-format -i ./tests/*.c

valgrind: test
	valgrind --tool=memcheck --leak-check=yes ./obj/tests/runner 2>&1 | grep "lost"

full_valgrind: test
	valgrind --tool=memcheck --leak-check=full ./obj/tests/runner

cppcheck:
	cppcheck ${CODE_SRC} ${TEST_SRC}

# ------------------------------ Составляющие --------------------------------------

${LIB}: ${CODE_OBJ}
	ar -rcs $@ $^


${CODE_OBJ_DIR}/%.o: ${CODE_DIR}/%.c
	mkdir -p ${CODE_OBJ_DIR}
	${CC} -c $< -o $@ ${CFLAGS}

${TEST_OBJ}: ${TEST_SRC} ${LIB} 
	mkdir -p ${TEST_OBJ_DIR}
	${CC} $^ -o ${TEST_OBJ_DIR}/runner ${CFLAGS} ${TEST_FLAGS}
	@echo "Tests are built ! \n"
	${TEST_OBJ_DIR}/./runner


