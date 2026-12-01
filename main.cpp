// **5 bilkul sahi hain**, bas **Turnaround Time** ke meaning me ek chhota sa correction hai:

// * **Arrival Time (AT)** — ✅ **Sahi.** Ye ek timestamp (point in time) hai, duration nahi.
// * **Burst Time (BT)** — ✅ **Sahi.** CPU par execute hone ka total duration.
// * **Completion Time (CT)** — ✅ **Sahi.** Jis timestamp par process poora khatam hua.
// * **Turnaround Time (TAT)** — ⚠️ **Formula sahi (`CT - AT`) **poore system me total kitni der raha** (Queue me wait + CPU par execution).
// * Sirf queue me kitni der wait kiya, use **Waiting Time** kehte hain.


// * **Waiting Time (WT)** — ✅ **Sahi.** `TAT - BT` (total time minus CPU execution time = ready queue me wait kiya hua time).
// * **Response Time (RT)** — ✅ **Sahi.** `First time CPU milne ka time - AT`.

#include <iostream>
using namespace std;

#define MAX 50

struct Process {
    int pid;
    int burst;
    int urgent; // 1 = Urgent (Front), 0 = Normal (Rear)
};

Process p[MAX];
int n = 0;

int cq[MAX], cqFront = -1, cqRear = -1;

void enqueue(int x) {
    if ((cqRear + 1) % MAX == cqFront) {
        cout<<"Queue Full"<<endl;
        return;
    }
    if (cqFront == -1) cqFront = cqRear = 0;
    else cqRear = (cqRear + 1) % MAX;
    cq[cqRear] = x;
}

int dequeue() {
    if (cqFront == -1) return -1;
    int x = cq[cqFront];
    if (cqFront == cqRear) cqFront = cqRear = -1;
    else cqFront = (cqFront + 1) % MAX;
    return x;
}

int dq[MAX], dqFront = -1, dqRear = -1;

void insertRear(int x) {
    if ((dqRear + 1) % MAX == dqFront) {
        cout<<"Deque Full"<<endl;
        return;
    }
    if (dqFront == -1) dqFront = dqRear = 0;
    else dqRear = (dqRear + 1) % MAX;
    dq[dqRear] = x;
}

void insertFront(int x) {
    if ((dqRear + 1) % MAX == dqFront) {
        cout<<"Deque Full"<<endl;
        return;
    }
    if (dqFront == -1) dqFront = dqRear = 0;
    else dqFront = (dqFront - 1 + MAX) % MAX;
    dq[dqFront] = x;
}

int deleteFront() {
    if (dqFront == -1) return -1;
    int x = dq[dqFront];
    if (dqFront == dqRear) dqFront = dqRear = -1;
    else dqFront = (dqFront + 1) % MAX;
    return x;
}

int deleteRear() {
    if (dqFront == -1) return -1;
    int x = dq[dqRear];
    if (dqFront == dqRear) dqFront = dqRear = -1;
    else dqRear = (dqRear - 1 + MAX) % MAX;
    return x;
}

void addProcess() {
    cout<<"Enter Process ID: ";
    cin>>p[n].pid;
    cout<<"Enter Burst Time: ";
    cin>>p[n].burst;
    cout<<"Type (1 = Urgent, 0 = Normal): ";
    cin>>p[n].urgent;
    n++;
    cout<<"Process Added!"<<endl;
}

void displayProcesses() {
    if (n == 0) {
        cout<<"No Processes!"<<endl;
        return;
    }
    cout<<endl<<"PID\tBurst\tType"<<endl;
    for (int i = 0; i < n; i++) {
        cout<<"P"<<p[i].pid<<"\t"<<p[i].burst<<"\t"<<(p[i].urgent == 1 ? "Urgent" : "Normal")<<endl;
    }
}

void roundRobin() {
    if (n == 0) {
        cout<<"Add processes first!"<<endl;
        return;
    }

    int q, rem[MAX];
    cout<<"Enter Time Quantum: ";
    cin>>q;

    cqFront = cqRear = -1;
    for (int i = 0; i < n; i++) {
        rem[i] = p[i].burst;
        enqueue(i);
    }

    int time = 0;
    cout<<endl<<"--- Round Robin (Circular Queue) ---"<<endl;

    while (cqFront != -1) {
        int k = dequeue();

        if (rem[k] > q) {
            cout<<"P"<<p[k].pid<<" runs ("<<time<<" to "<<time + q<<")"<<endl;
            time = time + q;
            rem[k] = rem[k] - q;
            enqueue(k);
        } else {
            cout<<"P"<<p[k].pid<<" runs ("<<time<<" to "<<time + rem[k]<<") -> DONE"<<endl;
            time = time + rem[k];
            rem[k] = 0;
            int wt = time - p[k].burst;
            cout<<"   [CT="<<time<<", TAT="<<time<<", WT="<<wt<<"]"<<endl;
        }
    }
}

void dequeScheduling() {
    if (n == 0) {
        cout<<"Add processes first!"<<endl;
        return;
    }

    dqFront = dqRear = -1;
    for (int i = 0; i < n; i++) {
        if (p[i].urgent == 1) insertFront(i);
        else insertRear(i);
    }

    int time = 0;
    cout<<endl<<"--- Urgent/Normal Scheduling (Deque) ---"<<endl;

    while (dqFront != -1) {
        int k = deleteFront();
        cout<<"P"<<p[k].pid<<" runs ("<<time<<" to "<<time + p[k].burst<<")"<<endl;
        time = time + p[k].burst;
        int wt = time - p[k].burst;
        cout<<"   [CT="<<time<<", TAT="<<time<<", WT="<<wt<<"]"<<endl;
    }
}

int main() {
    int choice;

    while (true) {
        cout<<endl<<"=== CPU PROCESS SCHEDULING SIMULATOR ==="<<endl;
        cout<<"1. Add Process"<<endl;
        cout<<"2. Display Processes"<<endl;
        cout<<"3. Round Robin (Circular Queue)"<<endl;
        cout<<"4. Urgent/Normal (Deque)"<<endl;
        cout<<"5. Exit"<<endl;
        cout<<"Enter choice: ";

        if (!(cin>>choice)) {
            cout<<"Enter correct input!"<<endl;
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1: addProcess(); break;
            case 2: displayProcesses(); break;
            case 3: roundRobin(); break;
            case 4: dequeScheduling(); break;
            case 5:
                cout<<"Exiting... Thank You!"<<endl;
                return 0;
            default:
                cout<<"Enter correct input!"<<endl;
        }
    }
}
