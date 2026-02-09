# School Management System (C)

A **menu-driven School Management System** implemented in **C** using **file handling**.  
This project allows managing student records with proper validation, safe updates, and deletion confirmation.

---

## Features

- Add new student records
- Display all students
- Search student using **Class + Roll Number**
- Update student details with **user-selected fields**
- Delete student with **confirmation (Y/N)**
- Persistent storage using **binary files**
- Prevents duplicate:
  - Admission numbers (global)
  - Roll numbers within the same class

---

##  Data Model

Each student record contains:
- Admission Number (unique across school)
- Class (e.g., `10A`, `ECE-B`)
- Roll Number (unique within class)
- Name
- Age
- Grade (e.g., `A+`, `B`, `Pass`)

---

##  Technologies Used

- **Language:** C  
- **Concepts:**  
  - Structures  
  - File handling (`rb`, `wb`, `ab`, `rb+`)  
  - Menu-driven programming  
  - String handling  
  - Input validation  

---

## File Handling Strategy

- Student records are stored in a binary file: `students.dat`
- Deletion is handled safely using a temporary file (`temp.dat`)
- Records are rewritten excluding the deleted student

---

##  Validation Rules

- Admission number must be **unique across all students**
- Roll number must be **unique within the same class**
- Update and delete operations are performed only after identifying the student using **Class + Roll Number**
- Delete operation requires **user confirmation**

---

##  Menu Options
- Add student

- Display all students

- Search student 

- Delete student 

- Update student 

- Exit


---

##  Learning Outcomes

- Practical understanding of **file-based data management**
- Implementation of **real-world constraints and validations**
- Hands-on experience with **CRUD operations in C**

---

## How to Run

1. Clone the repository
2. Compile the program:
   ```bash
   gcc school_management.c -o school
