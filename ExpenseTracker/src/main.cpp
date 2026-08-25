#include "ExpenseTracker.h"
#include <exception>
#include <iostream>
#include <string>

int main(){
    ExpenseTracker e;
    int id;
    double amount;
    std::string category;
    std::string description;
    std::string date;


    std::cout << "Enter the ID, Amount, category, description and date: " << std::endl;
    std::cin >> id;
    std::cin >> amount;
    std::cin >> category;
    std::cin.ignore();
    std::getline(std::cin, description);
    std::getline(std::cin, date);
    
    try{
    e.addExpense(id, amount, category, description, date);
    e.saveToFile("abc.csv");
    e.listAll();
    }
    catch (const std::exception& ex){
        std::cout << "Error: " << ex.what() << std::endl;
    }

    return 0;
}