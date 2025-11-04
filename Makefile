
newton_basins: newton_basins.cpp
	g++ $(CXXFLAGS) -Wall -o $@ $< `Magick++-config --cppflags --cxxflags --ldflags --libs`

clean:
	rm -f *.o newton_basins
