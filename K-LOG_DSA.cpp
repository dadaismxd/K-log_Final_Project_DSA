#include <iostream>
#include <fstream>
#include <map>
#include <string>

using namespace std;

struct Drama {
    string title;
    string episode;
    string status;
    string rating;
    Drama* next;
};

class DramaList {
private:
    Drama* head;

public:
    DramaList() {
        head = NULL;
    }

    void addDrama(string title, string episode) {
        Drama* newDrama = new Drama{title, episode, "Watching", "Not Rated", NULL};

        if (head == NULL) {
            head = newDrama;
        } else {
            Drama* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newDrama;
        }
    }

    void showDramas() {
        Drama* temp = head;
        int i = 1;

        cout << "\nYour K-Dramas:\n";

        if (head == NULL) {
            cout << "No dramas yet\n";
            return;
        }

        while (temp != NULL) {
            cout << i++ << ". "
                 << temp->title << " | Ep: " << temp->episode
                 << " | " << temp->status
                 << " | Rating: " << temp->rating << endl;
            temp = temp->next;
        }
    }

    void updateEpisode(int pos, string newEp) {
        Drama* temp = head;
        int i = 1;

        while (temp != NULL) {
            if (i == pos) {
                temp->episode = newEp;
                cout << "Updated!\n";
                return;
            }
            temp = temp->next;
            i++;
        }

        cout << "Invalid selection\n";
    }

    void markCompleted(int pos, string rating) {
        Drama* temp = head;
        int i = 1;

        while (temp != NULL) {
            if (i == pos) {
                temp->status = "Completed";
                temp->rating = rating;
                cout << "Completed!\n";
                return;
            }
            temp = temp->next;
            i++;
        }

        cout << "Invalid selection\n";
    }

    void saveToFile(ofstream& file) {
        Drama* temp = head;

        while (temp != NULL) {
            file << temp->title << "|"
                 << temp->episode << "|"
                 << temp->status << "|"
                 << temp->rating << endl;
            temp = temp->next;
        }
    }

    void loadFromFile(ifstream& file) {
        string line;

        while (getline(file, line)) {
            Drama* d = new Drama;

            size_t p1 = line.find("|");
            size_t p2 = line.find("|", p1 + 1);
            size_t p3 = line.find("|", p2 + 1);

            d->title = line.substr(0, p1);
            d->episode = line.substr(p1 + 1, p2 - p1 - 1);
            d->status = line.substr(p2 + 1, p3 - p2 - 1);
            d->rating = line.substr(p3 + 1);
            d->next = NULL;

            if (head == NULL) {
                head = d;
            } else {
                Drama* temp = head;
                while (temp->next != NULL)
                    temp = temp->next;
                temp->next = d;
            }
        }
    }
};

map<string, string> accounts;

void loadAccounts() {
    ifstream file("accounts.txt");
    string user, pass;

    while (file >> user >> pass) {
        accounts[user] = pass;
    }
}

void saveAccounts() {
    ofstream file("accounts.txt");

    for (auto acc : accounts) {
        file << acc.first << " " << acc.second << endl;
    }
}

void mainSystem(string username) {
    DramaList list;

    ifstream file(username + ".txt");
    if (file) list.loadFromFile(file);

    string menu[] = {
        "1. Add Drama",
        "2. Update Episode",
        "3. Mark Completed",
        "4. Show Dramas",
        "5. Exit"
    };

    int choice;

    do {
        cout << "\nK-Log Menu\n";

        for (int i = 0; i < 5; i++)
            cout << menu[i] << endl;

        cout << "Choose: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string title, ep;

            cout << "Title: ";
            getline(cin, title);

            cout << "Episode: ";
            getline(cin, ep);

            list.addDrama(title, ep);
        }

        else if (choice == 2) {
            list.showDramas();

            int pos;
            string ep;

            cout << "Select #: ";
            cin >> pos;
            cin.ignore();

            cout << "New Episode: ";
            getline(cin, ep);

            list.updateEpisode(pos, ep);
        }

        else if (choice == 3) {
            list.showDramas();

            int pos;
            string rating;

            cout << "Select #: ";
            cin >> pos;
            cin.ignore();

            cout << "Rating: ";
            getline(cin, rating);

            list.markCompleted(pos, rating);
        }

        else if (choice == 4) {
            list.showDramas();
        }

    } while (choice != 5);

    ofstream out(username + ".txt");
    list.saveToFile(out);
}

int main() {
    loadAccounts();

    int choice;
    string username, password;

    cout << "Welcome to K-Log Diary\n";
    cout << "1. Login\n2. Register\nChoose: ";
    cin >> choice;
    cin.ignore();

    cout << "Username: ";
    getline(cin, username);

    if (choice == 1) {
        cout << "Password: ";
        getline(cin, password);

        if (accounts.find(username) != accounts.end() &&
            accounts[username] == password) {

            cout << "Login Success!\n";
            mainSystem(username);
        } else {
            cout << "Invalid login\n";
        }
    }

    else if (choice == 2) {
        cout << "Password: ";
        getline(cin, password);

        if (accounts.find(username) != accounts.end()) {
            cout << "Username already exists\n";
        } else {
            accounts[username] = password;
            saveAccounts();

            cout << "Registered!\n";
            mainSystem(username);
        }
    }

    saveAccounts();

    return 0;
}