#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>
#include <limits>
using namespace std;
enum class Priority { LOW = 1, MEDIUM, HIGH };
enum class Status   { PENDING = 1, COMPLETED };
string pStr(Priority p) {
    return p == Priority::HIGH ? "High" : p == Priority::MEDIUM ? "Medium" : "Low";
}
string sStr(Status s) {
    return s == Status::COMPLETED ? "Completed" : "Pending";
}
class Task {
protected:
    int id;
    string title, deadline;
    Priority priority;
    Status status;
    static int counter;
public:
    Task(string t, Priority p, string dl)
        : title(t), priority(p), deadline(dl), status(Status::PENDING) {
        id = ++counter;
    }
    virtual ~Task() = default;
    virtual void display() const = 0;
    virtual string getType() const = 0;
    int      getId()       const { return id; }
    string   getTitle()    const { return title; }
    Priority getPriority() const { return priority; }
    Status   getStatus()   const { return status; }
    void setStatus(Status s) { status = s; }
    bool operator>(const Task& o) const {
        return static_cast<int>(priority) > static_cast<int>(o.priority);
    }
};
int Task::counter = 0;
class RegularTask : public Task {
public:
    RegularTask(string t, Priority p, string dl)
        : Task(t, p, dl) {}
    string getType() const override { return "Regular"; }
    void display() const override {
        cout << "  [" << id << "] " << title
             << " | " << pStr(priority)
             << " | " << deadline
             << " | " << sStr(status)
             << " [Regular]\n";
    }
};
class UrgentTask : public Task {
    string note;
public:
    UrgentTask(string t, string dl, string n)
        : Task(t, Priority::HIGH, dl), note(n) {}
    string getType() const override { return "Urgent"; }
    void display() const override {
        cout << "  [" << id << "] " << title
             << " | HIGH | " << deadline
             << " | " << sStr(status)
             << " [URGENT: " << note << "]\n";
    }
};
class ReminderTask : public Task {
    string remindAt;
public:
    ReminderTask(string t, Priority p, string dl, string time)
        : Task(t, p, dl), remindAt(time) {}

    string getType() const override { return "Reminder"; }
    void display() const override {
        cout << "  [" << id << "] " << title
             << " | " << pStr(priority)
             << " | " << deadline
             << " | " << sStr(status)
             << " [Remind @ " << remindAt << "]\n";
    }
};
int getValidInt(int min, int max) {
    int val;
    while (true) {
        cin >> val;
        if (cin.fail() || val < min || val > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid input. Enter a number between " << min << " and " << max << ": ";
        } else {
            return val;
        }
    }
}
class Planner {
    vector<unique_ptr<Task>> tasks;
public:
    void addTask() {
        cout << "\n  Task type (1=Regular  2=Urgent  3=Reminder): ";
        int type = getValidInt(1, 3);
        string title, deadline;
        cout << "  Title: ";
        cin.ignore();
        getline(cin, title);
        cout << "  Deadline (e.g. 2025-12-31): ";
        cin >> deadline;
        if (type == 1) {
            cout << "  Priority (1=Low  2=Medium  3=High): ";
            int p = getValidInt(1, 3);
            tasks.push_back(make_unique<RegularTask>(title, static_cast<Priority>(p), deadline));
        } else if (type == 2) {
            string note;
            cout << "  Urgent note: ";
            cin.ignore();
            getline(cin, note);
            tasks.push_back(make_unique<UrgentTask>(title, deadline, note));
        } else {
            cout << "  Priority (1=Low  2=Medium  3=High): ";
            int p = getValidInt(1, 3);
            string time;
            cout << "  Remind at (e.g. 08:00AM): ";
            cin >> time;
            tasks.push_back(make_unique<ReminderTask>(title, static_cast<Priority>(p), deadline, time));
        }

        cout << "  Task added successfully!\n";
    }
    void viewAll() const {
        if (tasks.empty()) {
            cout << "  No tasks found.\n";
            return;
        }
        cout << "\n--- All Tasks (" << tasks.size() << ") ---\n";
        for (const auto& t : tasks)
            t->display();
    }
    void markDone() {
        viewAll();
        if (tasks.empty()) return;

        cout << "\n  Enter task ID to mark complete: ";
        int id = getValidInt(1, numeric_limits<int>::max());
        for (auto& t : tasks) {
            if (t->getId() == id) {
                if (t->getStatus() == Status::COMPLETED) {
                    cout << "  Task is already completed.\n";
                } else {
                    t->setStatus(Status::COMPLETED);
                    cout << "  Marked as complete!\n";
                }
                return;
            }
        }
        cout << "  Task ID not found.\n";
    }
    void deleteTask() {
        viewAll();
        if (tasks.empty()) return;
        cout << "\n  Enter task ID to delete: ";
        int id = getValidInt(1, numeric_limits<int>::max());
        auto it = find_if(tasks.begin(), tasks.end(),
                          [id](const unique_ptr<Task>& t) { return t->getId() == id; });
        if (it != tasks.end()) {
            cout << "  Deleted: \"" << (*it)->getTitle() << "\"\n";
            tasks.erase(it);
        } else {
            cout << "  Task ID not found.\n";
        }
    }
    void showAdvisor() const {
        cout << "\n--- Decision Advisor: Top Priority Pending Tasks ---\n";
        vector<Task*> pending;
        for (const auto& t : tasks)
            if (t->getStatus() == Status::PENDING)
                pending.push_back(t.get());
        sort(pending.begin(), pending.end(),
             [](Task* a, Task* b) { return *a > *b; });
        int shown = 0;
        for (Task* t : pending) {
            t->display();
            if (++shown == 3) break;
        }
        if (shown == 0)
            cout << "  All tasks completed! Great work.\n";
    }
    void showStats() const {
        int total = static_cast<int>(tasks.size());
        int done  = 0;
        int high  = 0, medium = 0, low = 0;
        for (const auto& t : tasks) {
            if (t->getStatus() == Status::COMPLETED) done++;
            if (t->getPriority() == Priority::HIGH)   high++;
            if (t->getPriority() == Priority::MEDIUM) medium++;
            if (t->getPriority() == Priority::LOW)    low++;
        }
        cout << "\n--- Statistics ---\n";
        cout << "  Total  : " << total            << "\n";
        cout << "  Done   : " << done             << "\n";
        cout << "  Pending: " << (total - done)   << "\n";
        cout << "  High   : " << high             << "\n";
        cout << "  Medium : " << medium           << "\n";
        cout << "  Low    : " << low              << "\n";
        if (total > 0) {
            int pct = (done * 100) / total;
            cout << "  Progress: " << pct << "% complete\n";
        }
    }
};
int main() {
    Planner planner;
    int choice;
    do {
        cout << "\n*******************************\n";
        cout << "    Daily Planning System\n";
        cout << "******************************\n";
        cout << "  1. Add Task\n";
        cout << "  2. View All Tasks\n";
        cout << "  3. Mark Task Complete\n";
        cout << "  4. Delete Task\n";
        cout << "  5. Decision Advisor\n";
        cout << "  6. Statistics\n";
        cout << "  0. Exit\n";
        cout << "------------------------------\n";
        cout << "  Choice: ";
        choice = getValidInt(0, 6);
        switch (choice) {
            case 1: planner.addTask();     break;
            case 2: planner.viewAll();     break;
            case 3: planner.markDone();    break;
            case 4: planner.deleteTask();  break;
            case 5: planner.showAdvisor(); break;
            case 6: planner.showStats();   break;
            case 0: cout << "  Goodbye! Stay productive.\n"; break;
        }
    } while (choice != 0);
    return 0;
}