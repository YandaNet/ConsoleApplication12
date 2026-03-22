#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


class Task {
private:
    string text;
    string type;
    string status;
    int priority;

public:
    Task(string text, string type, string status, int priority) {
        this->text = text;
        this->type = type;
        this->status = status;
        this->priority = priority;
    }

    string get_text() const
    {
        return text;
    }
    string get_type() const
    {
        return type;
    }
    string get_status() const
    {
        return status;
    }
    int get_priority() const
    {
        return priority;
    }
};

class IStrategySort {
public:
    virtual void sort(vector<Task>& tasks) = 0;
    virtual ~IStrategySort() {}
};


class SortByPriority : public IStrategySort {
public:
    void sort(vector<Task>& tasks) override {
        std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) { return a.get_priority() < b.get_priority(); });
    }
};


class SortByStatus : public IStrategySort {
public:
    void sort(vector<Task>& tasks) override {
        std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) { return a.get_status() < b.get_status(); });
    }
};


class SortByType : public IStrategySort {
public:
    void sort(vector<Task>& tasks) override {
        std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) { return a.get_type() < b.get_type(); });
    }
};


class IObserve {
public:
    virtual void update(string msg) = 0;
    virtual ~IObserve() {}
};

class Logger : public IObserve {
public:
    void update(string msg) override {
        cout << "[Logger]: " << msg << endl;
    }
};

class Sender : public IObserve {
public:
    void update(string msg) override {
        cout << "[Send]: " << msg << endl;
    }
};


class TaskManager {
private:
    vector<Task> tasks;
    vector<IObserve*> observers;
    IStrategySort* strategy = 0;

public:
    void setStrategy(IStrategySort* strat) {
        strategy = strat;
    }

    void addObserver(IObserve* obj) {
        observers.push_back(obj);
    }

    void notify(string msg) {
        for (auto ob : observers)
            ob->update(msg);
    }

    void addTask(Task t) {
        tasks.push_back(t);
        notify("Task added: " + t.get_text());
    }

    void sortTasks() {
        if (strategy) {
            strategy->sort(tasks);
            notify("Tasks sorted");
        }
    }

    void show() {
        cout << "=== TASKS ===" << endl;
        for (auto& t : tasks) {
            cout << t.get_text() << " , " << t.get_type() << " , " << t.get_status() << " , priority: " << t.get_priority() << endl;
        }
    }
};
int main() {

    TaskManager manager;

    Logger log;
    Sender sen;

    manager.addObserver(&log);
    manager.addObserver(&sen);

    manager.addTask(Task("Do HW", "type2", "new", 3));
    manager.addTask(Task("Write code", "type1", "done", 1));
    manager.addTask(Task("Sleep", "type3", "new", 2));

    manager.show();



    SortByPriority s1;
    manager.setStrategy(&s1);
    manager.sortTasks();
    manager.show();

    SortByStatus s2;
    manager.setStrategy(&s2);
    manager.sortTasks();
    manager.show();

    SortByType s3;
    manager.setStrategy(&s3);
    manager.sortTasks();
    manager.show();
}