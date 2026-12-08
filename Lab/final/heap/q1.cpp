#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

class patient {
public:
    string name;
    string signs;   // vital signs / chief complaint
    int age;
    int arr;        // arrival time (smaller = arrived earlier)
    int score;      // urgency score (LOWER score = MORE urgent in Min-Heap)

    patient() {
        name = "nill";
        signs = "nill";
        age = -1;
        arr = -1;
        score = 1000;
    }

    patient(string n, string s, int a, int arrival, int sc) {
        name = n;
        signs = s;
        age = a;
        arr = arrival;   // fixed shadowing bug (arr = arr)
        score = sc;
    }
};

class heap {
    patient pt[100];
    int size;

    // Helper: bubble UP when score decreases (patient becomes MORE urgent)
    void heapifyUp(int i) {
        while (i > 1 && pt[i].score < pt[i / 2].score) {
            swap(pt[i], pt[i / 2]);
            i /= 2;
        }
    }

    // Helper: sink DOWN when score increases (patient becomes LESS urgent) or after deletion
    void heapifyDown(int i) {
        while (true) {
            int lft = 2 * i;
            int rgt = 2 * i + 1;
            int smallest = i;

            if (lft <= size && pt[lft].score < pt[smallest].score) {
                smallest = lft;
            }
            if (rgt <= size && pt[rgt].score < pt[smallest].score) {
                smallest = rgt;
            }
            if (smallest == i) {
                break;
            }
            swap(pt[i], pt[smallest]);
            i = smallest;
        }
    }

public:
    heap() {
        size = 0; // 1-indexed: valid elements are from pt[1] to pt[size]
    }

    // TASK 2: Calculate priority score (lower number = higher urgency)
    int priority(string sign, int age, int arr) {
        int res = 100; // base score for mild cases

        if (sign == "critical" || sign == "cardiac") {
            res = 10;
        } else if (sign == "fracture" || sign == "bleeding") {
            res = 30;
        } else if (sign == "fever") {
            res = 50;
        }

        // Age factor: elderly (>60) or infants (<5) get higher priority (lower score)
        if (age > 60 || age < 5) {
            res -= 10;
        }

        // Arrival factor: earlier arrival slightly breaks ties
        res += arr;
        return res;
    }

    // TASK 3: Add new patient with calculated priority
    void insert(string name, string sign, int age, int arr) {
        if (size >= 99) return;
        int sc = priority(sign, age, arr);

        size++;
        pt[size] = patient(name, sign, age, arr, sc);
        heapifyUp(size);
    }

    // TASK 1 / Queue operation: Extract most urgent patient (root at index 1)
    patient treatNext() {
        if (size == 0) {
            return patient();
        }
        patient top = pt[1];
        pt[1] = pt[size];
        size--;
        if (size > 0) {
            heapifyDown(1);
        }
        return top;
    }

    // TASK 4: Update a patient's condition by name and fix heap position
    void update(string pname, string upsign) {
        int ind = -1;
        for (int i = 1; i <= size; i++) {
            if (pt[i].name == pname) {
                ind = i;
                break;
            }
        }
        if (ind == -1) {
            cout << "Patient not found.\n";
            return;
        }

        int oldScore = pt[ind].score;
        pt[ind].signs = upsign;
        pt[ind].score = priority(upsign, pt[ind].age, pt[ind].arr);

        // Restore Min-Heap property depending on whether urgency increased or decreased
        if (pt[ind].score < oldScore) {
            heapifyUp(ind);
        } else if (pt[ind].score > oldScore) {
            heapifyDown(ind);
        }
    }

    // TASK 5: Prevent starvation by gradually increasing priority (decreasing score) of waiting patients
    void updatePriority() {
        for (int i = 1; i <= size; i++) {
            pt[i].score -= 2; // waiting patients get more urgent over time
        }
        // Notice: subtracting the same value from all elements preserves heap order!
    }

    void display() {
        cout << "\n--- Current ER Queue (Heap Order) ---\n";
        for (int i = 1; i <= size; i++) {
            cout << i << ". " << pt[i].name
                 << " | Condition: " << pt[i].signs
                 << " | Age: " << pt[i].age
                 << " | Score: " << pt[i].score << endl;
        }
    }

    bool isEmpty() {
        return size == 0;
    }
};

int main() {
    heap er;

    // 1. Add patients (name, condition, age, arrival_time)
    er.insert("Ali", "fever", 25, 1);        // score: 50 + 1 = 51
    er.insert("Sara", "critical", 40, 2);    // score: 10 + 2 = 12
    er.insert("Usman", "fever", 68, 3);      // score: 50 - 10 + 3 = 43
    er.insert("Zainab", "fracture", 30, 4);  // score: 30 + 4 = 34

    er.display();

    // 2. Time passes -> prevent starvation
    cout << "\n[Time passes: aging waiting patients...]\n";
    er.updatePriority();

    // 3. Ali's condition worsens from "fever" to "critical"
    cout << "[Update: Ali's condition turned critical!]\n";
    er.update("Ali", "critical");
    er.display();

    // 4. Treat patients in priority order
    cout << "\n--- Treating Patients ---\n";
    while (!er.isEmpty()) {
        patient p = er.treatNext();
        cout << "Treating: " << p.name << " (" << p.signs << ", Score: " << p.score << ")\n";
    }

    return 0;
}