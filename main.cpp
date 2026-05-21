/**
 * ============================================================
 *  Movie Manager — Combined Demo (OnlineGDB version)
 *  Student 1: Mahimul Islam Shimul  (App 1)
 *  Student 2: Ahad Ibna Ashraf      (App 2)
 * ============================================================   
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include <limits>

using namespace std;

/* ── COLORS ─────────────────────────────────────────────── */
#define GREEN  "\033[1;32m"
#define RED    "\033[1;31m"
#define YELLOW "\033[1;33m"
#define CYAN   "\033[1;36m"
#define BOLD   "\033[1m"
#define RESET  "\033[0m"

const string FILE_NAME = "movies.txt";

/* ============================================================
   CLASS: Movie
   Core data structure used by both students.
   - operator<< for display  (operator overloading)
   - operator== for comparison (operator overloading)
   - serialize / deserialize for file I/O
   ============================================================ */
class Movie {
public:
    string title;
    string description;
    int duration;

    Movie() : duration(0) {}

    Movie(const string& t, const string& d, int dur)
        : title(t), description(d), duration(dur) {}

    // Operator overloading: print a movie with cout << movie
    friend ostream& operator<<(ostream& os, const Movie& m) {
        os << BOLD << m.title << RESET
           << " (" << m.duration << " min)\n"
           << "   " << m.description;
        return os;
    }

    // Operator overloading: compare two movies by title
    bool operator==(const Movie& other) const {
        return title == other.title;
    }

    // Save to file as:  Inception|A thief...|148
    string serialize() const {
        return title + "|" + description + "|" + to_string(duration);
    }

    // Load from file line:  Inception|A thief...|148
    static Movie deserialize(const string& line) {
        istringstream ss(line);
        string t, d, dur;
        if (!getline(ss, t, '|') || !getline(ss, d, '|') || !getline(ss, dur))
            throw runtime_error("Bad record: " + line);
        return Movie(t, d, stoi(dur));
    }
};

/* ============================================================
   CLASS: MovieCatalog  (Student 1 — Mahimul)
   Stores the built-in list of available movies.
   Uses std::vector — STL container.
   Association: has-a collection of Movie objects.
   ============================================================ */
class MovieCatalog {
private:
    vector<Movie> movies; // STL vector

public:
    MovieCatalog() {
        movies = {
            {"Inception",       "A thief enters dreams to steal secrets.",                148},
            {"Interstellar",    "A team travels through a wormhole to save humanity.",    169},
            {"The Matrix",      "A hacker discovers reality is a simulation.",             136},
            {"The Godfather",   "A mafia family struggles for power and legacy.",          175},
            {"Avatar",          "A marine explores and fights to protect an alien world.", 162},
            {"Parasite",        "A poor family schemes to work for a rich family.",        132},
            {"The Dark Knight", "Batman faces the chaotic criminal known as the Joker.",  152},
            {"Forrest Gump",    "A man with low IQ witnesses major historical events.",    142}
        };
    }

    // Case-insensitive title search
    const Movie* findByTitle(const string& title) const {
        string lower = title;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        for (const auto& m : movies) {
            string ml = m.title;
            transform(ml.begin(), ml.end(), ml.begin(), ::tolower);
            if (ml == lower) return &m;
        }
        return nullptr;
    }

    const vector<Movie>& getAll() const { return movies; }
};

/* ============================================================
   CLASS: WatchedList  (Student 2 — Ahad)
   Manages the user's personal watched movies list.
   Uses std::list — STL container.
   Handles reading/writing to movies.txt.
   Association: has-a collection of Movie objects.
   ============================================================ */
class WatchedList {
private:
    list<Movie> movies; // STL list
    string filePath;

public:
    WatchedList(const string& path = "movies.txt") : filePath(path) {}

    // Load from file on startup
    void loadFromFile() {
        ifstream file(filePath);
        if (!file.is_open()) return;
        movies.clear();
        string line;
        while (getline(file, line))
            if (!line.empty())
                try { movies.push_back(Movie::deserialize(line)); } catch (...) {}
        file.close();
    }

    // Save to file after every change
    bool saveToFile() const {
        ofstream file(filePath);
        if (!file.is_open()) return false;
        for (const auto& m : movies) file << m.serialize() << "\n";
        file.close();
        return true;
    }

    bool addMovie(const Movie& movie) {
        if (contains(movie.title)) return false;
        movies.push_back(movie);
        return saveToFile();
    }

    bool deleteMovie(const string& title) {
        string lower = title;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        auto it = find_if(movies.begin(), movies.end(), [&](const Movie& m) {
            string ml = m.title;
            transform(ml.begin(), ml.end(), ml.begin(), ::tolower);
            return ml == lower;
        });
        if (it == movies.end()) return false;
        movies.erase(it);
        return saveToFile();
    }

    bool contains(const string& title) const {
        string lower = title;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        return any_of(movies.begin(), movies.end(), [&](const Movie& m) {
            string ml = m.title;
            transform(ml.begin(), ml.end(), ml.begin(), ::tolower);
            return ml == lower;
        });
    }

    const list<Movie>& getAll() const { return movies; }
    size_t count() const { return movies.size(); }
};

/* ============================================================
   TEMPLATE FUNCTION: printAll
   Works with ANY STL container (vector, list, etc.)
   as long as elements support operator<<.
   This is the template function required by the assignment.
   ============================================================ */
template <typename Container>
void printAll(const Container& container, const string& emptyMsg) {
    if (container.empty()) {
        cout << RED << emptyMsg << RESET << "\n";
        return;
    }
    int i = 1;
    for (const auto& item : container) {
        cout << YELLOW << i++ << ". " << RESET << item << "\n\n";
    }
}

/* ── HELPERS ─────────────────────────────────────────────── */

void pause() {
    cout << "\n" << GREEN << "Press Enter to continue..." << RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void clearScreen() {
    cout << "\033[H\033[2J";
}

void printFileLine(const string& label, const string& value) {
    cout << "  " << CYAN << label << RESET << ": " << value << "\n";
}

// Show what movies.txt currently contains
void showFileContents() {
    ifstream file(FILE_NAME);
    cout << "\n" << BOLD << "── movies.txt (shared file) ──" << RESET << "\n";
    if (!file.is_open() || file.peek() == ifstream::traits_type::eof()) {
        cout << RED << "  (file is empty — nothing watched yet)" << RESET << "\n";
        return;
    }
    string line;
    while (getline(file, line))
        if (!line.empty()) cout << "  " << CYAN << line << RESET << "\n";
    file.close();
}

/* ============================================================
   APP 1  (Student 1 — Mahimul)
   Commands: view_available, add_watched
   ============================================================ */
void runApp1(MovieCatalog& catalog, WatchedList& watchedList) {
    while (true) {
        clearScreen();
        cout << GREEN << "╔══════════════════════════════════╗\n"
             << "║   APP 1 — Mahimul Islam Shimul   ║\n"
             << "╚══════════════════════════════════╝" << RESET << "\n\n";
        cout << "Simulating command:  " << GREEN << "./app1 <command>" << RESET << "\n\n";
        cout << "  1. " << GREEN << "view_available" << RESET << "       — list catalog\n";
        cout << "  2. " << GREEN << "add_watched <title>" << RESET << "  — add to watched\n";
        cout << "  3. " << GREEN << "show movies.txt" << RESET << "      — see shared file\n";
        cout << "  0. Back to main menu\n\n";
        cout << "Choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        clearScreen();

        if (choice == 0) break;

        // ── view_available ──────────────────────────────────
        if (choice == 1) {
            cout << GREEN << "$ ./app1 view_available" << RESET << "\n\n";
            cout << BOLD << "===== Available Movies =====" << RESET << "\n\n";
            printAll(catalog.getAll(), "Catalog is empty.");
            cout << "Total: " << catalog.getAll().size() << " movies.\n";
            pause();
        }

        // ── add_watched <title> ─────────────────────────────
        else if (choice == 2) {
            cout << GREEN << "$ ./app1 add_watched <title>" << RESET << "\n\n";
            cout << "Available movies:\n";
            for (size_t i = 0; i < catalog.getAll().size(); i++)
                cout << "  " << YELLOW << i+1 << "." << RESET
                     << " " << catalog.getAll()[i].title << "\n";
            cout << "\nEnter title: ";
            string title;
            getline(cin, title);

            cout << "\n" << GREEN << "$ ./app1 add_watched " << title << RESET << "\n\n";

            const Movie* found = catalog.findByTitle(title);
            if (!found) {
                cout << RED << "Error: \"" << title << "\" not found in catalog.\n" << RESET;
                cout << "Tip: check spelling or use view_available to see titles.\n";
            } else if (watchedList.contains(found->title)) {
                cout << YELLOW << "\"" << found->title
                     << "\" is already in your watched list.\n" << RESET;
            } else if (watchedList.addMovie(*found)) {
                cout << GREEN << "Added: " << RESET << *found << "\n";
                showFileContents();
            } else {
                cout << RED << "Error: could not save to file.\n" << RESET;
            }
            pause();
        }

        // ── show file ───────────────────────────────────────
        else if (choice == 3) {
            showFileContents();
            pause();
        }
    }
}

/* ============================================================
   APP 2  (Student 2 — Ahad)
   Commands: view_watched, delete_watched
   ============================================================ */
void runApp2(WatchedList& watchedList) {
    while (true) {
        clearScreen();
        cout << "\033[1;35m╔══════════════════════════════════╗\n"
             << "║     APP 2 — Ahad Ibna Ashraf     ║\n"
             << "╚══════════════════════════════════╝" << RESET << "\n\n";
        cout << "Simulating command:  \033[1;35m./app2 <command>" << RESET << "\n\n";
        cout << "  1. \033[1;35mview_watched" << RESET << "              — show watched list\n";
        cout << "  2. \033[1;35mdelete_watched <title>" << RESET << "    — remove from list\n";
        cout << "  3. \033[1;35mshow movies.txt" << RESET << "           — see shared file\n";
        cout << "  0. Back to main menu\n\n";
        cout << "Choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        clearScreen();

        if (choice == 0) break;

        // ── view_watched ────────────────────────────────────
        if (choice == 1) {
            cout << "\033[1;35m$ ./app2 view_watched" << RESET << "\n\n";
            cout << BOLD << "===== Watched Movies =====" << RESET << "\n\n";
            printAll(watchedList.getAll(), "Your watched list is empty. Use App 1 to add movies!");
            if (watchedList.count() > 0)
                cout << "Total: " << watchedList.count() << " movie(s).\n";
            pause();
        }

        // ── delete_watched <title> ──────────────────────────
        else if (choice == 2) {
            cout << "\033[1;35m$ ./app2 delete_watched <title>" << RESET << "\n\n";

            if (watchedList.count() == 0) {
                cout << RED << "Nothing to delete — watched list is empty.\n" << RESET;
                pause();
                continue;
            }

            cout << "Watched movies:\n";
            int i = 1;
            for (const auto& m : watchedList.getAll())
                cout << "  " << YELLOW << i++ << "." << RESET << " " << m.title << "\n";

            cout << "\nEnter title to delete: ";
            string title;
            getline(cin, title);

            cout << "\n\033[1;35m$ ./app2 delete_watched " << title << RESET << "\n\n";

            if (!watchedList.contains(title)) {
                cout << RED << "Error: \"" << title << "\" is not in your watched list.\n" << RESET;
                cout << "Tip: use view_watched to see exact titles.\n";
            } else if (watchedList.deleteMovie(title)) {
                cout << GREEN << "Removed: \"" << title << "\" from watched list.\n" << RESET;
                showFileContents();
            } else {
                cout << RED << "Error: could not save changes.\n" << RESET;
            }
            pause();
        }

        // ── show file ───────────────────────────────────────
        else if (choice == 3) {
            showFileContents();
            pause();
        }
    }
}

/* ============================================================
   MAIN MENU
   ============================================================ */
int main() {
    MovieCatalog catalog;
    WatchedList watchedList(FILE_NAME);
    watchedList.loadFromFile();

    while (true) {
        clearScreen();
        cout << BOLD
             << "╔══════════════════════════════════════╗\n"
             << "║         MOVIE MANAGER DEMO           ║\n"
             << "║  C++ Project — Programming 2026      ║\n"
             << "╚══════════════════════════════════════╝\n" << RESET << "\n";

        cout << "  " << GREEN << "1. Open App 1" << RESET
             << "  →  Mahimul Islam Shimul\n"
             << "     " << GREEN << "view_available" << RESET << "  |  "
             << GREEN << "add_watched <title>" << RESET << "\n\n";

        cout << "  \033[1;35m2. Open App 2" << RESET
             << "  →  Ahad Ibna Ashraf\n"
             << "     \033[1;35mview_watched\033[0m  |  "
             << "\033[1;35mdelete_watched <title>\033[0m\n\n";

        cout << "  " << CYAN << "3. Show movies.txt" << RESET
             << "  →  see the shared file\n\n";

        cout << "  0. Exit\n\n";
        cout << "Choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) runApp1(catalog, watchedList);
        else if (choice == 2) runApp2(watchedList);
        else if (choice == 3) { clearScreen(); showFileContents(); pause(); }
        else if (choice == 0) {
            cout << GREEN << "\nGoodbye!\n" << RESET;
            break;
        }
    }

    return 0;
}