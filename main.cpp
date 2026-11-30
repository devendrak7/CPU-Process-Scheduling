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
    if (n == MAX) {
        cout<<"Limit reached!"<<endl;
        return;
    }
    cout<<"Enter Process ID: ";
    cin>>p[n].pid;
    cout<<"Enter Burst Time: ";
    cin>>p[n].burst;
    cout<<"Type (1 = Urgent, 0 = Normal): ";
    cin>>p[n].urgent;

    if (p[n].burst <= 0 || (p[n].urgent != 0 && p[n].urgent != 1)) {
        cout<<"Invalid input!"<<endl;
        return;
    }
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
        cout<<"P"<<p[i].pid<<"\t"<<p[i].burst<<"\t"
            <<(p[i].urgent == 1 ? "Urgent" : "Normal")<<endl;
    }
}

void roundRobin() {
    if (n == 0) {
        cout<<"Add processes first!"<<endl;
        return;
    }

    int q, rem[MAX], ct[MAX];
    cout<<"Enter Time Quantum: ";
    cin>>q;
    if (q <= 0) {
        cout<<"Invalid Quantum!"<<endl;
        return;
    }

    cqFront = cqRear = -1;
    for (int i = 0; i < n; i++) {
        rem[i] = p[i].burst;
        enqueue(i); // Sabhi processes queue me daal do
    }

    int time = 0;
    cout<<endl<<"--- Round Robin (Circular Queue) ---"<<endl<<"Gantt Chart: ";

    while (cqFront != -1) {
        int k = dequeue();
        int run = (rem[k] < q) ? rem[k] : q;

        cout<<"| P"<<p[k].pid<<"("<<time<<"-"<<time + run<<") ";
        time += run;
        rem[k] -= run;

        if (rem[k] > 0) enqueue(k); // Kaam bacha ho toh wapas rear me
        else ct[k] = time;          // Khatam ho gaya toh CT save karo
    }
    cout<<"|"<<endl;

    float avgWT = 0, avgTAT = 0;
    cout<<endl<<"PID\tBT\tCT\tTAT\tWT"<<endl;
    for (int i = 0; i < n; i++) {
        int tat = ct[i];
        int wt = tat - p[i].burst;
        avgTAT += tat;
        avgWT += wt;
        cout<<"P"<<p[i].pid<<"\t"<<p[i].burst<<"\t"<<ct[i]<<"\t"<<tat<<"\t"<<wt<<endl;
    }
    cout<<endl<<"Avg TAT: "<<avgTAT / n<<endl;
    cout<<"Avg WT : "<<avgWT / n<<endl;
}

void dequeScheduling() {
    if (n == 0) {
        cout<<"Add processes first!"<<endl;
        return;
    }

    dqFront = dqRear = -1;
    int ct[MAX] = {0};

    // Urgent -> Front, Normal -> Rear
    for (int i = 0; i < n; i++) {
        if (p[i].urgent == 1) insertFront(i);
        else insertRear(i);
    }

    int cancel;
    cout<<"Cancel last process from Rear? (1 = Yes, 0 = No): ";
    cin>>cancel;
    if (cancel == 1 && dqFront != -1) {
        int rem = deleteRear();
        cout<<"Process P"<<p[rem].pid<<" Cancelled!"<<endl;
    }

    int time = 0, count = 0;
    float avgWT = 0, avgTAT = 0;

    cout<<endl<<"--- Urgent/Normal Scheduling (Deque) ---"<<endl<<"Gantt Chart: ";
    while (dqFront != -1) {
        int k = deleteFront();
        cout<<"| P"<<p[k].pid<<"("<<time<<"-"<<time + p[k].burst<<") ";
        time += p[k].burst;
        ct[k] = time;
        count++;
    }
    cout<<"|"<<endl;

    cout<<endl<<"PID\tType\tBT\tCT\tTAT\tWT"<<endl;
    for (int i = 0; i < n; i++) {
        if (ct[i] == 0) {
            cout<<"P"<<p[i].pid<<"\t"<<(p[i].urgent ? "Urgent" : "Normal")<<"\t"<<p[i].burst<<"\tCANCELLED"<<endl;
            continue;
        }
        int tat = ct[i];
        int wt = tat - p[i].burst;
        avgTAT += tat;
        avgWT += wt;
        cout<<"P"<<p[i].pid<<"\t"<<(p[i].urgent ? "Urgent" : "Normal")<<"\t"<<p[i].burst<<"\t"<<ct[i]<<"\t"<<tat<<"\t"<<wt<<endl;
    }

    if (count > 0) {
        cout<<endl<<"Avg TAT: "<<avgTAT / count<<endl;
        cout<<"Avg WT : "<<avgWT / count<<endl;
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
