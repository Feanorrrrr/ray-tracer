CXX = g++
CXXFLAGS = -std=c++17 -O2 -fopenmp -pthread
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system -fopenmp -pthread

TARGET = ray_tracing
SRCS = main.cpp Geometry.cpp Scene.cpp RayTracer.cpp
OBJS = $(SRCS:.cpp=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
