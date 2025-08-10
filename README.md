# 🏦 Bank of Pain - Banking Management System

A comprehensive C++ console-based banking management system that simulates real-world banking operations including user management, transactions, currency exchange, and loyalty programs.

## 📋 Project Overview

This is a sophisticated banking system that demonstrates advanced C++ programming concepts including:
- **File I/O operations** for data persistence
- **Multi-dimensional arrays** for complex data management
- **Encryption/Decryption** for secure data storage
- **User authentication** with role-based access control
- **Real-time currency conversion** with dynamic exchange rates
- **Transaction history tracking** with automatic interest calculations
- **Loyalty point system** with tier-based benefits

## ✨ Features

### 🔐 User Management
- **Admin Panel**: Full control over user accounts, deposits, and system management
- **User Accounts**: Personal banking operations with secure login
- **Account Types**: Gold, Silver, and Bronze membership tiers with different benefits
- **Secure Authentication**: Encrypted password storage using Caesar cipher

### 💰 Banking Operations
- **Cash Deposits**: Support for multiple currencies (USD, EUR, GBP, AED, SAR, PKR)
- **Cash Withdrawals**: With currency conversion options
- **Money Transfers**: Inter-account transfers with transaction history
- **Utility Bill Payments**: Electricity, gas, water, internet, and phone bills
- **Savings Account**: Automatic interest calculations based on account tier

### 🌍 Currency Exchange
- **Real-time Rates**: Dynamic exchange rates that change daily
- **Multi-currency Support**: Convert between PKR and 5 major currencies
- **Bidirectional Conversion**: Both buying and selling foreign currency

### 🎯 Loyalty Program
- **Tier-based Rewards**: Different point systems for Gold/Silver/Bronze members
- **Transaction Bonuses**: Points earned on transactions above certain thresholds
- **Discount System**: Use points for bill payment discounts (5%, 10%, 20%)

### 📊 Account Features
- **Transaction History**: Last 10 transactions automatically tracked
- **Interest Rates**: 
  - Gold: 3% interest rate, 500 initial loyalty points
  - Silver: 2% interest rate, 250 initial loyalty points  
  - Bronze: 1% interest rate, 100 initial loyalty points
- **Account Numbers**: Unique 12-digit codes with tier identification

## 🚀 How to Run

### Prerequisites
- **C++ Compiler**: GCC, Clang, or any C++11+ compatible compiler
- **Windows OS**: The project uses Windows-specific headers (`windows.h`)

### Compilation
```bash
# Using GCC
g++ -o bank_system main.cpp

# Using Clang
clang++ -o bank_system main.cpp

# Using MSVC (Visual Studio)
cl main.cpp /Fe:bank_system.exe
```

### Execution
```bash
# Run the compiled executable
./bank_system

# On Windows
bank_system.exe
```

## 🔧 System Requirements

- **Operating System**: Windows (uses `windows.h` for console operations)
- **Memory**: Minimal RAM requirements
- **Storage**: ~1MB for program and data files
- **Console**: Windows Command Prompt or PowerShell

## 📁 File Structure

```
BankingManagementProject/
├── main.cpp              # Main program source code
├── logindetails.txt      # Encrypted user login credentials
├── userdata.txt          # Encrypted user account data
├── usercount.txt         # Total number of users in system
└── README.md             # This documentation file
```

## 👥 Default Accounts

The system comes with pre-configured accounts:

### Admin Account
- **Username**: `admin`
- **Password**: `admin`
- **Access**: Full system control

### Sample User Accounts
- **Username**: `user1`, **Password**: `password123`
- **Username**: `user2`, **Password**: `password456`
- **Username**: `user3`, **Password**: `password789`

## 🎮 Usage Guide

### For Users
1. **Login** with username and password
2. **Choose Operations**:
   - Withdraw money (with currency conversion)
   - View account details
   - Transfer money to other users
   - Pay utility bills
   - Convert currency
3. **Earn Loyalty Points** on transactions
4. **Use Points** for bill payment discounts

### For Admins
1. **Login** with admin credentials
2. **Manage Users**:
   - Add new user accounts
   - Delete or modify existing accounts
   - Process cash deposits
   - Apply interest to savings accounts
3. **Monitor System** and user activities

## 🔒 Security Features

- **Data Encryption**: All sensitive data is encrypted using Caesar cipher
- **Password Protection**: Secure login system
- **Input Validation**: Character restrictions to prevent injection attacks
- **File-based Storage**: Persistent data across program sessions

## 💡 Technical Implementation

### Data Structures
- **Multi-dimensional Arrays**: Efficient storage of user data and transactions
- **File I/O**: Persistent data storage with automatic loading/saving
- **String Manipulation**: Advanced string operations for account management

### Algorithms
- **Encryption/Decryption**: Custom Caesar cipher implementation
- **Interest Calculation**: Simple and compound interest formulas
- **Currency Conversion**: Real-time exchange rate calculations
- **Transaction Management**: FIFO-based transaction history

## 🎯 Learning Outcomes

This project demonstrates mastery of:
- **Object-Oriented Programming** concepts
- **Data Structures** and algorithms
- **File Handling** and persistence
- **Security** and encryption
- **User Interface** design
- **System Architecture** planning
- **Error Handling** and validation

## 🚧 Limitations & Future Improvements

### Current Limitations
- Windows-specific implementation
- Console-based interface
- Limited to 100 users maximum
- Basic encryption (Caesar cipher)

### Potential Enhancements
- **Cross-platform compatibility** (Linux/macOS)
- **Graphical User Interface** (GUI)
- **Database integration** (SQLite/MySQL)
- **Enhanced security** (AES encryption, hashing)
- **Network capabilities** (multi-user access)
- **Advanced reporting** and analytics
- **Mobile app** development

## 🤝 Contributing

This is a learning project, but suggestions and improvements are welcome! Feel free to:
- Report bugs or issues
- Suggest new features
- Improve the code structure
- Add documentation

## 📝 License

This project is created for educational purposes. Feel free to use, modify, and learn from it.

## 👨‍💻 Author

**Student ID**: Muhammad Ibrahim Farrukh 
**Project**: First C++ Programming Project  
**Year**: 2022

---

**Note**: This is a demonstration project and should not be used for actual banking operations. It's designed to showcase C++ programming skills and software design principles.
