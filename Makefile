OPT := -O2
OUTPUT := OUTPUT

CXX = u++					# uC++ compiler
#CXX = /u/cs343/cfa-cc/bin/cfa			# CFA compiler
CXXFLAGS = -g -Wall -Wextra -multi -MMD ${OPT} -D"${VIMPL}" -D"${OUTPUT}" -D"${BCHECK}" # compiler flags

ifeq ("${OUTPUT}","NOOUTPUT")
	CXXFLAGS += -nodebug
endif
MAKEFILE_NAME = ${firstword ${MAKEFILE_LIST}}	# makefile name

OBJECTS = config.o Printer.o Bank.o Parent.o WATCard.o WATCardOffice.o Groupoff.o \
	NameServer.o VendingMachine.o BottlingPlant.o Truck.o Student.o main.o # list of object files
DEPENDS = ${OBJECTS:.o=.d}			# substitute ".o" with ".d"
EXEC = soda

.PHONY : all clean

all : ${EXEC}					# build all executables

#############################################################

${EXEC} : ${OBJECTS}
	${CXX} ${CXXFLAGS} $^ -o $@

#############################################################

${OBJECTS} : ${MAKEFILE_NAME}			# OPTIONAL : changes to this file => recompile

-include ${DEPENDS}				# include *.d files containing program dependences

clean :						# remove files that can be regenerated
	rm -f *.d ${OBJECTS} ${EXEC}