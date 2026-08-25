#pragma once
#include <iterator>
#include <sstream>
#include <vector>
#include "Expense.h"
#include <string>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <fstream>

class ExpenseTracker{
private:
    std::vector<Expense> expenses;

public:
    void addExpense(int id, double amount, std::string category, std::string description, std::string date){

        expenses.emplace_back(id, amount, category, description, date);
    }
    void removeExpense(int id){
        auto it = std::find_if(
            expenses.begin(),
            expenses.end(),
            [id] (const Expense& e){
                return e.getId() == id;
            }
        );
        if(it != expenses.end()){
            expenses.erase(it);
        }
        else{
            throw std::invalid_argument("ID not found!");
        }
    }
    double getTotal() const {
        double totalAmt = 0;
        for(const auto& e : expenses){
            totalAmt += e.getAmount();
        }
        return totalAmt;
    }
    double getTotalByCategory(std::string category) const{
        double total = 0;
        for(const auto& e : expenses){
            if(e.getCategory() == category){
                total += e.getAmount();
            }
        }
        return total;
    }
    void listAll() const {
        if(expenses.empty()){
            std::cout << "No expenses recorded." << std::endl;
            return;
        }
        for(const auto& e : expenses){
            std::cout << "ID: " << e.getId() << std::endl;
            std::cout << "Amount: " << e.getAmount() << std::endl;
            std::cout << "Desc: " << e.getDesc() << std::endl;
            std::cout << "category: " << e.getCategory() << std::endl;
            std::cout << "date: " << e.getDate() << std::endl;
        }
    }

    void saveToFile(std::string filename) const {
        std::ofstream file(filename, std::ios::app);

        for(const auto& e: expenses){
            file << e.getId() << "," << e.getAmount() << "," << e.getCategory()
            << ",\"" << e.getDesc() << "\"," << e.getDate() << "\n";
        }
        
        file.close();
    }

    void loadFromFile(std::string filename){
        std::ifstream file(filename);

        std::string line;

        while(std::getline(file, line)){
            std::stringstream ss(line);
            std::string idStr, amountStr, category, desc, date;
            
            std::getline(ss, idStr, ',');
            std::getline(ss, amountStr, ',');
            std::getline(ss, category, ',');

            ss.ignore();
            std::getline(ss, desc, '"');
            ss.ignore();

            std::getline(ss, date);

            int id = std::stoi(idStr);
            double amount = std::stod(amountStr);

            addExpense(id, amount, category, desc, date);
        }
    }


};