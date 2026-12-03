CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -pedantic -O2
TARGET = UTCab

SOURCES = main.cpp User.cpp Car.cpp Trip.cpp ChargingPort.cpp \
          ChargingStation.cpp System.cpp

all: $(TARGET)

$(TARGET): $(SOURCES) $(wildcard *.h)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean