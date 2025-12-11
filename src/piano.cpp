#include "piano.h"

Key::Key(std::string name, std::string wavFile) {
    // code goes here

    noteName = name;
    noteSound = sf::SoundBuffer(wavFile);
}

Key::~Key() {
    // code goes here
}

void Key::playNote() {
    // code goes here
    sf::Sound sound(noteSound);
    sound.play();
    sf::sleep(sf::milliseconds(500));
}

void Key::printNote() {
    // code goes here
    std::cout << noteName << " ";
}


Piano::Piano() {
    keys[0] = Key("c1", "wav\\c1.wav");
    keys[1] = Key("c1s", "wav\\c1s.wav");
    keys[2] = Key("d1", "wav\\d1.wav");
    keys[3] = Key("d1s", "wav\\d1s.wav");
    keys[4] = Key("e1", "wav\\e1.wav");
    keys[5] = Key("f1", "wav\\f1.wav");
    keys[6] = Key("f1s", "wav\\f1s.wav");
    keys[7] = Key("g1", "wav\\g1.wav");
    keys[8] = Key("g1s", "wav\\g1s.wav");
    keys[9] = Key("a1", "wav\\a1.wav");
    keys[10] = Key("a1s", "wav\\a1s.wav");
    keys[11] = Key("b1", "wav\\b1.wav");
    keys[12] = Key("c2", "wav\\c2.wav");
}

Piano::~Piano() {
    songs.clear();
}

/*int Piano::getKey(std::string note) {
    if (note == "c1") return 0;
    if (note == "c1s") return 1;
    if (note == "d1") return 2;
    if (note == "d1s") return 3;
    if (note == "e1") return 4;
    if (note == "f1") return 5;
    if (note == "f1s") return 6;
    if (note == "g1") return 7;
    if (note == "g1s") return 8;
    if (note == "a1") return 9;
    if (note == "a1s") return 10;
    if (note == "b1") return 11;
    if (note == "c2") return 12;
    return 0;
}*/

 void Piano::createSong(std::string name, std::list<Key*> song) {
    /*std::string name;
    std::string newNote;
    std::list<Key> newSong;

    std::cout << "Enter the song name: ";
    std::cin >> name;

    std::cout << "Enter the first note (c1, c1s, d1, d1s, ... , c2): ";
    std::cin >> newNote;
    do {
        newSong.push_back(keys[getKey(newNote)]);

        std::cout << "Enter the next note (c1-c2), or 'q' to end song creation: ";
        std::cin >> newNote;
    } while(newNote != "q");
    std::cout << std::endl;*/

    songs[name] = song;
 }
 
 void Piano::deleteSong() {
    // code goes here
     std::string name;

     std::cout << "Enter the song you want to delete: ";
     std::cin >> name;

     songs.erase(name);
 }

 void Piano::playSong() {
    // code goes here
    std::string name;

    std::cout << "Enter the song you want to play: ";
    std::cin >> name;

    for (std::list<Key*>::iterator it = songs[name].begin(); it != songs[name].end(); it++) {
        (*it)->playNote();
    }
 }

 void Piano::printSong() {
     // code goes here
     std::string name;

     std::cout << "Enter the song you want to print: ";
     std::cin >> name;

     for (std::list<Key*>::iterator it = songs[name].begin(); it != songs[name].end(); it++) {
         (*it)->printNote();
     }
     
     std::cout << std::endl;
 }

 void Piano::showSongs() {
    // code goes here
     std::cout << "List of current songs: " << std::endl;
     for (std::unordered_map<std::string, std::list<Key*>>::iterator it = songs.begin(); it != songs.end(); it++) {
         std::cout << it->first << std::endl;
     }

 }

 void drawPianoVisuals(sf::RenderWindow* window) {
     // clear the window with black color
     window->clear(sf::Color::Black);

     // draw option bar at top
     sf::RectangleShape optionBar({ 808.f, 150.f });
     optionBar.setFillColor({ 108, 108, 108 });
     window->draw(optionBar);


     // draw keys for natural notes
     sf::RectangleShape naturals[8];
     for (int i = 0; i < 8; i++) {
         naturals[i].setSize({ 100.f, 250.f });
         naturals[i].setPosition({ i * 101.f, 150.f });
         window->draw(naturals[i]);
     }

     // draw keys for sharps
     sf::RectangleShape sharps[5];

     sharps[0].setPosition({ 81.f, 150.f });
     sharps[1].setPosition({ 182.f, 150.f });
     sharps[2].setPosition({ 383.f, 150.f });
     sharps[3].setPosition({ 484.f, 150.f });
     sharps[4].setPosition({ 585.f, 150.f });

     for (int i = 0; i < 5; i++) {
         sharps[i].setSize({ 40.f, 150.f });
         sharps[i].setFillColor(sf::Color::Black);
         window->draw(sharps[i]);
     }

     
 }

 void drawText(sf::RenderWindow* window) {
     sf::Font font("arial.ttf");

     sf::Text recordText(font);
     recordText.setString("Record");
     recordText.setPosition({ 40, 58 });
     recordText.setCharacterSize(24);
     recordText.setFillColor(sf::Color::Black);

     sf::Text deleteText(font);
     deleteText.setString("Delete");
     deleteText.setPosition({ 204, 58 });
     deleteText.setCharacterSize(24);
     deleteText.setFillColor(sf::Color::Black);

     sf::Text playText(font);
     playText.setString("Play");
     playText.setPosition({ 374, 58 });
     playText.setCharacterSize(24);
     playText.setFillColor(sf::Color::Black);

     sf::Text printText(font);
     printText.setString("Print");
     printText.setPosition({ 533, 58 });
     printText.setCharacterSize(24);
     printText.setFillColor(sf::Color::Black);

     sf::Text listText(font);
     listText.setString("List");
     listText.setPosition({ 699, 58 });
     listText.setCharacterSize(24);
     listText.setFillColor(sf::Color::Black);

     window->draw(recordText);
     window->draw(deleteText);
     window->draw(playText);
     window->draw(printText);
     window->draw(listText);
 }

 bool isInButton(sf::Vector2f mousePosition, sf::Vector2f buttonPosition, int buttonRadius) {
     sf::Vector2f buttonOffset = { static_cast<float>(buttonRadius), static_cast<float>(buttonRadius) };
     return (mousePosition - (buttonPosition + buttonOffset)).lengthSquared() <= (buttonRadius * buttonRadius);
 }

 bool isInKeys(sf::Vector2f mousePosition) {
     return (mousePosition.x > 0 && mousePosition.x < 808 && mousePosition.y > 150 && mousePosition.y < 400);
 }

 void Piano::addKeyPressed(sf::Vector2f mousePosition, std::list<Key*>* newSong) {
     // test if c1 was pressed
     if (mousePosition.x > 0 && mousePosition.x < 101 && mousePosition.y > 300 && mousePosition.y < 400) {
         std::cout << "c1" << std::endl;
         newSong->push_back(&keys[0]);
         keys[0].playNote();
     }

     // test if c1s was pressed
     if (mousePosition.x > 81 && mousePosition.x < 121 && mousePosition.y > 150 && mousePosition.y < 300) {
         std::cout << "c1s" << std::endl;
         newSong->push_back(&keys[1]);
         keys[1].playNote();
     }

     // test if d1 was pressed
     if (mousePosition.x > 101 && mousePosition.x < 202 && mousePosition.y > 300 && mousePosition.y < 400) {
         std::cout << "d1" << std::endl;
         newSong->push_back(&keys[2]);
         keys[2].playNote();
     }

     // test if d1s was pressed
     if (mousePosition.x > 182 && mousePosition.x < 222 && mousePosition.y > 150 && mousePosition.y < 300) {
         std::cout << "d1s" << std::endl;
         newSong->push_back(&keys[3]);
         keys[3].playNote();
     }

     // test if e1 was pressed
     if (mousePosition.x > 202 && mousePosition.x < 303 && mousePosition.y > 300 && mousePosition.y < 400) {
         std::cout << "e1" << std::endl;
         newSong->push_back(&keys[4]);
         keys[4].playNote();
     }

     // test if f1 was pressed
     if (mousePosition.x > 303 && mousePosition.x < 404 && mousePosition.y > 300 && mousePosition.y < 400) {
         std::cout << "f1" << std::endl;
         newSong->push_back(&keys[5]);
         keys[5].playNote();
     }

     // test if f1s was pressed
     if (mousePosition.x > 383 && mousePosition.x < 423 && mousePosition.y > 150 && mousePosition.y < 300) {
         std::cout << "f1s" << std::endl;
         newSong->push_back(&keys[6]);
         keys[6].playNote();
     }

     // test if g1 was pressed
     if (mousePosition.x > 404 && mousePosition.x < 505 && mousePosition.y > 300 && mousePosition.y < 400) {
         std::cout << "g1" << std::endl;
         newSong->push_back(&keys[7]);
         keys[7].playNote();
     }

     // test if g1s was pressed
     if (mousePosition.x > 484 && mousePosition.x < 524 && mousePosition.y > 150 && mousePosition.y < 300) {
         std::cout << "g1s" << std::endl;
         newSong->push_back(&keys[8]);
         keys[8].playNote();
     }

     // test if a1 was pressed
     if (mousePosition.x > 505 && mousePosition.x < 606 && mousePosition.y > 300 && mousePosition.y < 400) {
         std::cout << "a1" << std::endl;
         newSong->push_back(&keys[9]);
         keys[9].playNote();
     }

     // test if a1s was pressed
     if (mousePosition.x > 585 && mousePosition.x < 625 && mousePosition.y > 150 && mousePosition.y < 300) {
         std::cout << "a1s" << std::endl;
         newSong->push_back(&keys[10]);
         keys[10].playNote();
     }

     // test if b1 was pressed
     if (mousePosition.x > 606 && mousePosition.x < 707 && mousePosition.y > 300 && mousePosition.y < 400) {
         std::cout << "b1" << std::endl;
         newSong->push_back(&keys[11]);
         keys[11].playNote();
     }

     // test if c2 was pressed
     if (mousePosition.x > 707 && mousePosition.x < 808 && mousePosition.y > 300 && mousePosition.y < 400) {
         std::cout << "c2" << std::endl;
         newSong->push_back(&keys[12]);
         keys[12].playNote();
     }

 }


 int main() {
     sf::RenderWindow window(sf::VideoMode({ 808, 400 }), "Piano");

     Piano piano;

     while (window.isOpen())
     {
         // check all the window's events that were triggered since the last iteration of the loop
         while (const std::optional event = window.pollEvent())
         {
             // "close requested" event: we close the window
             if (event->is<sf::Event::Closed>())
                 window.close();
         }




         // draw the visuals for piano
         drawPianoVisuals(&window);

         sf::Vector2f recordPosition = { 30, 25 };
         sf::Vector2f deletePosition = {190, 25};
         sf::Vector2f playPosition = {350, 25};
         sf::Vector2f printPosition = {510, 25};
         sf::Vector2f listPosition = { 670, 25 };
         int buttonRadius = 50;
         sf::CircleShape buttons[5];

         buttons[0].setPosition(recordPosition);
         buttons[0].setFillColor(sf::Color::Red);
         
         buttons[1].setPosition(deletePosition);
         buttons[1].setFillColor(sf::Color::Magenta);

         buttons[2].setPosition(playPosition);
         buttons[2].setFillColor(sf::Color::White);

         buttons[3].setPosition(printPosition);
         buttons[3].setFillColor(sf::Color::Yellow);

         buttons[4].setPosition(listPosition);
         buttons[4].setFillColor(sf::Color::Cyan);




         // get mouse position and pressed status
         sf::Vector2f mousePosition = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
         bool mousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);




         // status variables
         static bool recordMode = false;

         // new song variables
         static std::string name;
         static std::list<Key*>* newSong;




         // checks if user clicks in record button
         if (isInButton(mousePosition, recordPosition, buttonRadius) && mousePressed) {
             bool toggle = false;
             
             if (!recordMode && !toggle) {
                 recordMode = true;
                 toggle = true;

                 std::cout << "Enter the song name: ";
                 std::cin >> name;

                 newSong = new std::list<Key*>;
             }
             
             if (recordMode && !toggle) {
                 recordMode = false;
                 toggle = true;

                 piano.createSong(name, *newSong);
             }

             sf::sleep(sf::milliseconds(300));
         }
         
         // run tasks if currently recording
         if (recordMode) {
             buttons[0].setFillColor(sf::Color::Green);

             if (isInKeys(mousePosition) && mousePressed) {
                 piano.addKeyPressed(mousePosition, newSong);
             }
         }




         // delete song if key pressed
         if (isInButton(mousePosition, deletePosition, buttonRadius) && mousePressed && !recordMode) {
             piano.deleteSong();
         }

         // play song if key pressed
         if (isInButton(mousePosition, playPosition, buttonRadius) && mousePressed && !recordMode) {
             piano.playSong();
         }

         // print song if key pressed
         if (isInButton(mousePosition, printPosition, buttonRadius) && mousePressed && !recordMode) {
             piano.printSong();
         }

         // print song if key pressed
         if (isInButton(mousePosition, listPosition, buttonRadius) && mousePressed && !recordMode) {
             piano.showSongs();
             sf::sleep(sf::milliseconds(500));
         }
         



         // end the current frame
         for (int i = 0; i < 5; i++) {
             buttons[i].setRadius(buttonRadius);
             window.draw(buttons[i]);
         }

         // draw text for buttons
         drawText(&window);

         window.display();
     }
    
     return 0;
 }
