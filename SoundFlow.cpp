/*
 * Project: SoundFlow Music Player
 * Description: A console-based music player simulation using Doubly Linked Lists.
 * Author: Aya Magdy
 * Date: Nov 2025
 */

#include <iostream>
#include <string>
#include <limits> // Required for input validation

using namespace std;

// --- Song Node Structure (Doubly Linked List Node) ---
struct SongNode {
    string title;
    string artist;
    SongNode* next; // Pointer to the next song
    SongNode* prev; // Pointer to the previous song

    // Constructor to initialize a new song
    SongNode(string t, string a) {
        title = t;
        artist = a;
        next = nullptr;
        prev = nullptr;
    }
};

// --- Playlist Class (Manages the Linked List) ---
class Playlist {
private:
    SongNode* head;        // Start of the playlist
    SongNode* tail;        // End of the playlist
    SongNode* currentSong; // Pointer to the currently playing song

public:
    // Constructor
    Playlist() {
        head = nullptr;
        tail = nullptr;
        currentSong = nullptr;
    }

    // Function to add a song to the end of the list
    void addSong(string title, string artist) {
        SongNode* newSong = new SongNode(title, artist);

        if (head == nullptr) {
            // If list is empty, this is the first song
            head = newSong;
            tail = newSong;
            currentSong = newSong;
        } else {
            // Add to the end and update links
            tail->next = newSong;
            newSong->prev = tail;
            tail = newSong; // Update tail pointer
        }
        cout << "\n[+] Added: " << title << " (" << artist << ")\n";
    }

    // Function to play the currently selected song
    void playCurrent() {
        if (currentSong == nullptr) {
            cout << "\n[!] Playlist is empty! Add some songs first.\n";
            return;
        }
        cout << "\n-----------------------------------\n";
        cout << " NOW PLAYING: 🎵 " << currentSong->title << " - " << currentSong->artist;
        cout << "\n-----------------------------------\n";
    }

    // Navigate to the next song
    void nextSong() {
        if (currentSong != nullptr && currentSong->next != nullptr) {
            currentSong = currentSong->next;
            playCurrent();
        } else {
            cout << "\n[!] End of playlist. No next song.\n";
        }
    }

    // Navigate to the previous song
    void prevSong() {
        if (currentSong != nullptr && currentSong->prev != nullptr) {
            currentSong = currentSong->prev;
            playCurrent();
        } else {
            cout << "\n[!] Start of playlist. No previous song.\n";
        }
    }

    // Display all songs in the playlist
    void showPlaylist() {
        if (head == nullptr) {
            cout << "\n[Empty Playlist]\n";
            return;
        }

        cout << "\n=== 📜 Current Playlist ===\n";
        SongNode* temp = head;
        int index = 1;
        while (temp != nullptr) {
            cout << index << ". " << temp->title << " (" << temp->artist << ")";
            if (temp == currentSong) cout << " <--- [PLAYING]";
            cout << endl;
            temp = temp->next;
            index++;
        }
        cout << "===========================\n";
    }

    // Destructor to clean up memory
    ~Playlist() {
        SongNode* temp = head;
        while (temp != nullptr) {
            SongNode* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }
};

// --- Main Function ---
int main() {
    Playlist myPlaylist;
    int choice;
    string t, a;

    // Pre-load some songs for demonstration
    myPlaylist.addSong("Tamally Maak", "Amr Diab");
    myPlaylist.addSong("Hello", "Adele");

    do {
        cout << "\n========== 🎧 SoundFlow Player ==========\n";
        cout << "1. Add New Song\n";
        cout << "2. Play Current Song\n";
        cout << "3. Next Track (>>)\n";
        cout << "4. Previous Track (<<)\n";
        cout << "5. Show Full Playlist\n";
        cout << "0. Exit\n";
        cout << "=========================================\n";
        cout << "Enter Choice: ";
        
        // Input Validation: Prevent infinite loop if user enters characters
        if (!(cin >> choice)) {
            cin.clear(); // Clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
            cout << "Invalid input! Please enter a number.\n";
            continue; // Restart loop
        }
        cin.ignore(); // Clear newline buffer

        switch (choice) {
            case 1:
                cout << "Enter Song Title: "; getline(cin, t);
                cout << "Enter Artist Name: "; getline(cin, a);
                myPlaylist.addSong(t, a);
                break;
            case 2: myPlaylist.playCurrent(); break;
            case 3: myPlaylist.nextSong(); break;
            case 4: myPlaylist.prevSong(); break;
            case 5: myPlaylist.showPlaylist(); break;
            case 0: cout << "Goodbye! Closing SoundFlow...\n"; break;
            default: cout << "Invalid option! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}