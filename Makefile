CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wno-class-memaccess -I.

TARGET   := sistema_taller
BUILD_DIR := build

SRCS := \
	main.cpp \
	interfaz/interfaz.cpp \
	mecanicos/mecanicos.cpp \
	mecanicos/OperacionesMecanicos.cpp \
	ordenes/OperacionesOrdenes.cpp \
	repuestos/repuestos.cpp \
	repuestos/OperacionesRepuestos.cpp \
	taller/taller.cpp \
	taller/OperacionesTaller.cpp \
	utilidades/formato.cpp \
	utilidades/validaciones.cpp \
	vehiculos/vehiculos.cpp \
	vehiculos/OperacionesVehiculos.cpp

OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

ifeq ($(OS),Windows_NT)
	EXE := $(TARGET).exe
	MKDIR_P = if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
	RM_RF   = if exist "$(subst /,\,$(BUILD_DIR))" rmdir /s /q "$(subst /,\,$(BUILD_DIR))"
	RM_EXE  = if exist "$(EXE)" del /q "$(EXE)"
else
	EXE := $(TARGET)
	MKDIR_P = mkdir -p $(dir $@)
	RM_RF   = rm -rf $(BUILD_DIR)
	RM_EXE  = rm -f $(EXE)
endif

.PHONY: all clean rebuild run

all: $(EXE)

$(EXE): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: %.cpp
	@$(MKDIR_P)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

run: $(EXE)
	./$(EXE)

clean:
	$(RM_RF)
	$(RM_EXE)

rebuild: clean all