# Bank Management System in C

A fully functional, console-based banking application built using the C programming language. This system utilizes advanced file-handling mechanisms to store customer data permanently in binary format.

## 🚀 Features
- **Account Creation:** Generates unique account profiles with secure data validation.
- **Persistent Storage:** Uses binary files (`.bin`) to ensure data is saved even after closing the program.
- **Real-Time Balance Updates:** Modifies specific file blocks using `fseek()` for optimized performance.
- **Transaction Safety:** Built-in validation checks to prevent overdrafts or duplicate account creation.
- **Admin Tools:** View specific account data or list all accounts in a structured table.

## 🛠️ How to Compile and Run

1. Clone or download the repository files.
2. Open your terminal or command prompt.
3. Compile the code using a C compiler (like GCC):
   ```bash
