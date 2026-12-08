
#include <iostream>
#include <string>
#include <algorithm>
#include <queue>

using namespace std;

class attendee {

public:
    int id;
    string ticket;
    int arrival;

    attendee(int i, string t, int a) {
        id = i;
        ticket = t;
        arrival = a;
    }
};


class event {

    queue<attendee> vip;
    queue<attendee> general;

    int available[10] = {0};

    int gates;
    int vip_time;
    int general_time;

    int total_waiting = 0;
    int total_processed = 0;
    int max_queue = 0;

public:

    event(int g, int vt, int gt) {
        gates = g;
        vip_time = vt;
        general_time = gt;
    }


    void add_attendee(attendee p) {

    if(p.ticket == "VIP") {
        vip.push(p);
    }
    else {
        general.push(p);
    }

    int current = vip.size() + general.size();

    if(current > max_queue) {
        max_queue = current;
    }
}
void process_attendees(int time) {

    for(int i=0; i<gates; i++) {

        if(available[i] <= time) {

            attendee p(0, "", 0);
            int processing_time;

            if(!vip.empty()) {

                p = vip.front();
                vip.pop();

                processing_time = vip_time;
            }

            else if(!general.empty()) {

                p = general.front();
                general.pop();

                processing_time = general_time;
            }

            else {
                continue;
            }

            int waiting = time - p.arrival;

            total_waiting += waiting;
            total_processed++;

            available[i] = time + processing_time;

        }
    }
}

void simulate(attendee people[], int n, int end_time) {

    int index = 0;

    for(int time=0; time<=end_time; time++) {

        // Add everyone arriving at this time.
        while(index<n && people[index].arrival == time) {

            add_attendee(people[index]);
            index++;
        }

        // Process people at available gates.
        process_attendees(time);
    }
}

void display_stats() {

    cout << "\nTotal processed: " << total_processed;

    cout << "\nTotal waiting time: " << total_waiting;

    if(total_processed > 0) {
        cout << "\nAverage waiting time: "
             << (float)total_waiting / total_processed;
    }

    cout << "\nMaximum queue length: " << max_queue << endl;
}



};


int main() {

    attendee people[] = {

        attendee(1, "VIP", 0),
        attendee(2, "General", 0),
        attendee(3, "General", 1),
        attendee(4, "VIP", 2),
        attendee(5, "General", 3),
        attendee(6, "VIP", 4),
        attendee(7, "General", 5)
    };

    int n = sizeof(people) / sizeof(people[0]);

    event e1(2, 2, 3);

    e1.simulate(people, n, 20);

    e1.display_stats();

    return 0;
}