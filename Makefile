CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LIBS     = -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system
TARGET   = MedicineRush

SRCS = main.cpp \
       Game.cpp \
       AssetManager.cpp \
       Player.cpp \
       ObstacleManager.cpp \
       World.cpp \
       HUD.cpp \
       Renderer.cpp \
       Particle.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
