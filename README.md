# TODOs_manager 📝
## Description

A lightweight To-Do List application built with C++20 and the Qt 6 framework. This project demonstrates clean desktop application architecture, safe memory management using modern C++ primitives, and robust data persistence.

![TODOs_manager screenshot](assets/screenshot.png)

## Features
 
 * Task Management: Easily add, complete, and delete tasks.
 * Smart Interaction: Toggle task states by clicking the checkbox.
 * Data Persistence: Automatic saving and loading of tasks using a structured JSON file.
 * Visual Feedback: Dynamic UI updates (striking out text and changing colors) based on the task's state.

## Technical Highlights
### 1. Modern C++ Memory Management (RAII)

The application avoids raw pointers for data ownership. Tasks are stored in a std::vector of standard smart pointers:
``` C++
std::vector<std::unique_ptr<Task>> m_tasks;
```

This guarantees zero memory leaks, as resources are automatically deallocated when a task is removed from the vector or when the application closes.

### 2. Decoupled Architecture (Model-View Separation)

The project isolates the core data logic from the presentation layer:

 * Business Logic & Persistence (Task class): Encapsulates task attributes and handles serialization/deserialization to QJsonObject.
 * UI & Presentation Logic (MainWindow class): Manages user interactions, widget lifecycles, and aesthetic state updates.

### 3. The "Silent Load" Signal Pattern

To prevent infinite recursive loops and performance drops during file loading, the application utilizes Qt's signal-blocking mechanism. This ensures that populating the UI from the JSON file does not trigger write-back events to the data vector prematurely.

## Installation & Build
### Prerequisites
 * Qt SDK (version 6.x or 5.15+)
 * CMake (version 3.10+)
 * A C++20 compatible compiler (GCC, Clang, or MSVC)

### Building via Command Line
``` Bash
# Clone the repository
git clone https://github.com/DrYaourt/TODOs_manager.git
cd TODOs_manager

# Create and enter build directory
mkdir build && cd build

# Configure and build
cmake ..
cmake --build .
```

## Future Improvements

While the application is fully functional, the following features and refactors are planned for future iterations:
 * **UX Safety** : Add a confirmation dialog when clicking "Reset" to prevent accidental data loss.
 * **Architecture** : Further decouple the architecture by implementing a custom `QAbstractListModel` to cleanly separate the data layer from the UI views.
 * **Extended Features** : Introduce task deadlines with date-picking support (QDateEdit) and visual indicators for overdue items.
 * **Search & Filter** : Add a search bar to filter tasks by keyword or completion status.
