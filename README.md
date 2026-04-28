# 📅 Daily Planning System

A console-based task management application built in **C++** that demonstrates core Object-Oriented Programming concepts including **Abstraction**, **Inheritance**, **Polymorphism**, and **Encapsulation** — with modern **smart pointer** memory management.

---

## 🚀 Features

- Add three types of tasks: Regular, Urgent, and Reminder
- View all tasks at a glance
- Mark tasks as complete
- Delete tasks by ID
- Decision Advisor — shows your top 3 highest-priority pending tasks
- Statistics dashboard with completion percentage
- Input validation to prevent crashes on bad input
- Automatic memory management using `unique_ptr` (no memory leaks)

---

## 🛠️ Tech Stack

| Tool | Details |
|------|---------|
| Language | C++17 |
| Paradigm | Object-Oriented Programming |
| Memory | Smart pointers (`unique_ptr`) |
| STL | `vector`, `algorithm`, `memory`, `limits` |

---

## 📁 Project Structure

```
daily-planning-system/
│
├── daily_planner.cpp      # Full source code (single-file project)
└── README.md              # This file
```

---

## 🧱 OOP Design

### Class Hierarchy

```
         ┌─────────────────┐
         │   Task (abstract)│
         │─────────────────│
         │ # id, title,    │
         │   deadline,     │
         │   priority,     │
         │   status        │
         │─────────────────│
         │ + display() = 0 │   ← Pure virtual (must override)
         │ + getType()  = 0│
         └────────┬────────┘
                  │  inherits
       ┌──────────┼──────────┐
       │          │          │
  RegularTask  UrgentTask  ReminderTask
  (any prio)  (always HIGH) (+ remindAt)
```

### Key OOP Concepts Used

| Concept | Where |
|---------|-------|
| **Abstraction** | `Task` is abstract — cannot be instantiated directly |
| **Inheritance** | `RegularTask`, `UrgentTask`, `ReminderTask` extend `Task` |
| **Polymorphism** | `t->display()` calls the right version at runtime via `virtual` |
| **Encapsulation** | Private/protected fields, exposed only via getters/setters |
| **Operator Overloading** | `operator>` on `Task` enables priority-based sorting |
| **Static Member** | `Task::counter` auto-generates unique IDs across all instances |

---

## 💾 Smart Pointers

This project uses `std::unique_ptr<Task>` instead of raw pointers:

```cpp
// Old way (manual, error-prone)
vector<Task*> tasks;
~Planner() { for (auto* t : tasks) delete t; }

// New way (automatic, safe)
vector<unique_ptr<Task>> tasks;
// No destructor needed — memory freed automatically!
```

**Why `unique_ptr` and not `shared_ptr`?**  
Each task belongs exclusively to the `Planner`. There is no shared ownership, so `unique_ptr` is the correct semantic choice.

---

## ▶️ How to Compile and Run

### On Linux / macOS

```bash
g++ -std=c++17 -Wall -o planner daily_planner.cpp
./planner
```

### On Windows (MinGW)

```bash
g++ -std=c++17 -Wall -o planner.exe daily_planner.cpp
planner.exe
```

### On Windows (MSVC)

```bash
cl /std:c++17 daily_planner.cpp /Fe:planner.exe
planner.exe
```

---

## 📸 Sample Output

```
******************************
    Daily Planning System
******************************
  1. Add Task
  2. View All Tasks
  3. Mark Task Complete
  4. Delete Task
  5. Decision Advisor
  6. Statistics
  0. Exit
------------------------------
  Choice: 2

--- All Tasks (3) ---
  [1] Submit assignment | High | 2025-05-01 | Pending [Regular]
  [2] Doctor appointment | HIGH | 2025-04-30 | Pending [URGENT: Don't reschedule!]
  [3] Call mom | Low | 2025-05-05 | Pending [Remind @ 07:00PM]
```

---

## 🔮 Future Improvements

- [ ] File persistence — save and load tasks from a `.txt` or `.json` file
- [ ] Date parsing with `<chrono>` to sort tasks by actual deadline
- [ ] Filter tasks by type, priority, or status
- [ ] Edit an existing task's title/deadline
- [ ] Colorized terminal output using ANSI codes
- [ ] GUI frontend using Qt or SFML

---

## 📚 Concepts This Project Covers

Perfect for demonstrating understanding of:

- Abstract classes and pure virtual functions
- Runtime polymorphism
- Inheritance hierarchies
- Smart pointers and RAII
- STL containers and algorithms (`vector`, `sort`, `find_if`)
- Operator overloading
- Static class members
- Input validation

---

## 👨‍💻 Author

**[Nandani Patel]**  
GitHub: [@Nandani-1809](https://github.com/Nandani-1809)

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
