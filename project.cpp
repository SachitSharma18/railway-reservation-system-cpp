#include <iostream> 
#include <vector> 
#include <queue> 
#include <unordered_set> 
#include <unordered_map> 
#include <string> 
#include <cstdlib> // for rand() 
using namespace std; 
 
// -------------------- Train1 Class -------------------- 
class Train1 { 
public: 
    int trainNo; 
    string trainName; 
    string source, destination; 
    string startTime, endTime; 
    float price; 
    int count; 
 
    Train1() { count = 0; } 
}; 
 
// -------------------- Passenger Node -------------------- 
class PassNode { 
public: 
    int Reg_no; 
    string fName, lName; 
    int age; 
    string gender; 
    string train_class; 
    PassNode* next; 
    string date; 
    int seatNo; 
 
    PassNode() { next = nullptr; seatNo = 0; } 
}; 
 
// -------------------- Seat Matrix -------------------- 
class SeatMatrix { 
public: 
    int seat[4][5]; 
    unordered_set<int> setSeats; 
    unordered_map<string, int> mapSeats; 
    queue<PassNode*> waiting; 
 
    SeatMatrix() { 
        int k = 11; 
        for(int i = 0; i < 4; i++) { 
            for(int j = 0; j < 5; j++) { 
                seat[i][j] = k++; 
                setSeats.insert(seat[i][j]); 
                mapSeats[to_string(i) + "," + to_string(j)] = seat[i][j]; 
            } 
        } 
    } 
 
    void display() { 
        cout << "U\tM\tL\tL\tU\n"; 
        for(int i = 0; i < 4; i++) { 
            for(int j = 0; j < 5; j++) { 
                cout << seat[i][j] << "\t"; 
            } 
            cout << "\n"; 
        } 
    } 
}; 
 
// -------------------- Operations -------------------- 
class Operations { 
public: 
    PassNode* book_ticket(PassNode* head, SeatMatrix &getSeat) { 
        PassNode* newNode = new PassNode(); 
 
        cout << "Enter first name: "; cin >> newNode->fName; 
        cout << "Enter last name: "; cin >> newNode->lName; 
        cout << "Age: "; cin >> newNode->age; 
        do { 
            cout << "Enter gender (F/M): "; cin >> newNode->gender; 
        } while(newNode->gender != "F" && newNode->gender != "M"); 
         
        newNode->Reg_no = rand() % 10000; 
 
        cout << "Select train class:\n1. Sleeper\n2. 1st AC\n3. 2nd AC\n4. 3rd AC\n"; 
        int choice; cin >> choice; 
        switch(choice) { 
            case 1: newNode->train_class = "Sleeper"; break; 
            case 2: newNode->train_class = "1st AC"; break; 
            case 3: newNode->train_class = "2nd AC"; break; 
            case 4: newNode->train_class = "3rd AC"; break; 
            default: newNode->train_class = "General"; break; 
        } 
 
        cout << "Enter date (dd/mm/yyyy): "; cin >> newNode->date; 
 
        if(getSeat.setSeats.empty()) { 
            cout << "No seats available. Added to waiting list.\n"; 
            newNode->seatNo = 0; 
            getSeat.waiting.push(newNode); 
        } else { 
            getSeat.display(); 
            cout << "Note: 0 = booked seat\n"; 
            int seatNo; 
            while(true) { 
                cout << "Enter seat number to book: "; cin >> seatNo; 
                if(getSeat.setSeats.find(seatNo) != getSeat.setSeats.end()) break; 
                cout << "Invalid or already booked.\n"; 
            } 
 
            for(int i = 0; i < 4; i++) { 
                for(int j = 0; j < 5; j++) { 
                    if(getSeat.seat[i][j] == seatNo) { 
                        getSeat.seat[i][j] = 0; 
                        break; 
                    } 
                } 
            } 
            getSeat.setSeats.erase(seatNo); 
            newNode->seatNo = seatNo; 
        } 
 
        cout << "\n----- Ticket -----\n"; 
        cout << "Name: " << newNode->fName << " " << newNode->lName << "\n"; 
        cout << "Age: " << newNode->age << ", Gender: " << newNode->gender << "\n"; 
        cout << "Reg. No.: " << newNode->Reg_no << ", Date: " << newNode->date << "\n"; 
        cout << "Class: " << newNode->train_class << ", Seat No.: " << newNode->seatNo << "\n"; 
 
        if(!head) return newNode; 
 
        PassNode* ptr = head; 
        while(ptr->next) ptr = ptr->next; 
        ptr->next = newNode; 
        return head; 
    } 
 
    void display_passenger(PassNode* head) { 
        if(!head) { cout << "No passengers found.\n"; return; } 
        PassNode* ptr = head; 
        while(ptr) { 
            cout << "\nName: " << ptr->fName << " " << ptr->lName << "\n"; 
            cout << "Age: " << ptr->age << ", Gender: " << ptr->gender << "\n"; 
            cout << "Reg. No.: " << ptr->Reg_no << ", Date: " << ptr->date << "\n"; 
            cout << "Class: " << ptr->train_class << ", Seat: " << ptr->seatNo << "\n"; 
            ptr = ptr->next; 
        } 
    } 
 
    PassNode* cancelBooking(PassNode* head, SeatMatrix &q) { 
        if(!head) { cout << "No bookings to cancel.\n"; return nullptr; } 
 
        int seatNum; 
        cout << "Enter seat number to cancel: "; cin >> seatNum; 
 
        PassNode* temp = head; 
        PassNode* prev = nullptr; 
 
        if(temp && temp->seatNo == seatNum) { 
            head = temp->next; 
            cout << "Booking cancelled.\n"; 
            waitingToConfirm(seatNum, q, head); 
            delete temp; 
            return head; 
        } 
 
        while(temp && temp->seatNo != seatNum) { 
            prev = temp; 
            temp = temp->next; 
        } 
 
        if(!temp) { cout << "Seat not found.\n"; return head; } 
 
        prev->next = temp->next; 
        cout << "Booking cancelled.\n"; 
        waitingToConfirm(seatNum, q, head); 
        delete temp; 
        return head; 
    } 
 
    void waitingToConfirm(int seatNumber, SeatMatrix &q, PassNode* &head) { 
        if(q.waiting.empty()) { 
            for(auto &entry : q.mapSeats) { 
                if(entry.second == seatNumber) { 
                    string key = entry.first; 
                    int i = stoi(key.substr(0, key.find(','))); 
                    int j = stoi(key.substr(key.find(',') + 1)); 
                    q.seat[i][j] = seatNumber; 
                    break; 
                } 
            } 
        } else { 
            q.setSeats.insert(seatNumber); 
            PassNode* wait = q.waiting.front(); 
            q.waiting.pop(); 
            wait->seatNo = seatNumber; 
 
            for(int i = 0; i < 4; i++) { 
                for(int j = 0; j < 5; j++) { 
                    if(q.seat[i][j] == seatNumber) { q.seat[i][j] = 0; break; } 
                } 
            } 
 
            if(!head) head = wait; 
            else { 
                PassNode* ptr = head; 
                while(ptr->next) ptr = ptr->next; 
                ptr->next = wait; 
            } 
            cout << "Waiting passenger assigned to seat: " << seatNumber << "\n"; 
        } 
    } 
}; 
 
// -------------------- Train Manager -------------------- 
class Operation2 { 
public: 
    vector<Train1> T; 
    Operations obj; 
    vector<PassNode*> heads; 
    vector<SeatMatrix> seats; 
 
    Operation2() { 
        T.resize(5); 
        heads.resize(5, nullptr); 
        seats.resize(5); 
        T[0].trainNo = 101; T[0].trainName = "Rajdhani Express"; 
        T[1].trainNo = 102; T[1].trainName = "Shatabdi Express"; 
        T[2].trainNo = 103; T[2].trainName = "Duronto Express"; 
        T[3].trainNo = 104; T[3].trainName = "Garib Rath"; 
        T[4].trainNo = 105; T[4].trainName = "Humsafar Express"; 
    } 
 
    void bookTrain() { 
        cout << "Available Trains:\n"; 
        for(int i = 0; i < 5; i++) 
            cout << i+1 << ". " << T[i].trainName << " (Train No: " << T[i].trainNo << ")\n"; 
        int choice; cin >> choice; choice--; 
        if(choice >= 0 && choice < 5) 
            heads[choice] = obj.book_ticket(heads[choice], seats[choice]); 
    } 
 
    void displayAllPassengers() { 
        for(int i = 0; i < 5; i++) { 
            cout << "\nPassengers in " << T[i].trainName << ":\n"; 
            obj.display_passenger(heads[i]); 
        } 
    } 
 
    void cancel() { 
        cout << "Choose train (1-5) to cancel from:\n"; 
        for(int i = 0; i < 5; i++) cout << i+1 << ". " << T[i].trainName << "\n"; 
        int choice; cin >> choice; choice--; 
        if(choice >= 0 && choice < 5) 
            heads[choice] = obj.cancelBooking(heads[choice], seats[choice]); 
    } 
}; 
 
// -------------------- Main -------------------- 
int main() { 
    Operation2 op; 
    while(true) { 
        cout << "\n--- Railway Registration System ---\n"; 
        cout << "1. Book Train\n2. Display All Passengers\n3. Cancel Booking\n4. Exit\n"; 
        cout << "Enter your choice: "; 
        int ch; cin >> ch; 
        switch(ch) { 
            case 1: op.bookTrain(); break; 
            case 2: op.displayAllPassengers(); break; 
            case 3: op.cancel(); break; 
            case 4: exit(0); 
            default: cout << "Invalid choice.\n"; break; 
        } 
    } 
    return 0; 
}

