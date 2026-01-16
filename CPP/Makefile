CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = building_construction.exe
SRCS = main.cpp User.cpp AdminUser.cpp Construction.cpp BuildingProject.cpp ResidentialBuilding.cpp CommercialBuilding.cpp InstitutionalBuilding.cpp UserManager.cpp ConstructionManager.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /Q $(subst /,\,$(OBJS)) $(TARGET)

.PHONY: all clean