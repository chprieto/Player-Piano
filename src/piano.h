#include <list>
#include <unordered_map>
#include <string>
#include <iostream>

#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>

class Key {
   private:
	std::string noteName; // string that has note name e.g. C, D, etc.
	sf::SoundBuffer noteSound; // SFML class that holds wav file for playing sound 

   public:
	Key(std::string name = "c1", std::string wavFile = "wav\\c1.wav"); // constructor to set key name and sound
	~Key(); // destructor for key, frees memory for SoundBuffer

	void playNote(); // play the sound corresponding to the note
	void printNote(); // print the name of the note
};

class Piano {
   private:
	Key keys[13]; // array of the thirteen keys that can be played
	std::unordered_map<std::string, std::list<Key*>> songs; // a hash map of songs, each represented by a linked list of notes

	int getKey(std::string note); // helper function when adding notes to song
	
   public:
	Piano(); // constructor for piano, sets all keys in key array to correct notes
	~Piano(); // destructor for piano, deletes all created songs

	void createSong(std::string name, std::list<Key*> song); // creates linked list, with series of notes, adds that list to hashmap with its name as key
	void addKeyPressed(sf::Vector2f mousePosition, std::list<Key*>* newSong); // gets mouse position, adds the key the mouse is in
	void deleteSong(); // deletes song, passed name used for key 
	void playSong(); // traverses linked list, playing notes as it does
	void printSong(); // traverses linked list, printing notes as it does.
	void showSongs(); // prints a list of all song names in hashmap
};
