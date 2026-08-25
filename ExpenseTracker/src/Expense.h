#pragma once
#include <string>
#include <stdexcept>
#include <vector>

class Expense{
private:
    int id;
    double amount;
    std::string category;
    std::string description;
    std::string date;

public:
    Expense(int id, double amount,std::string category, std::string desc, std::string date){

        if(id < 0 || amount <= 0){
            throw std::invalid_argument("ID or Amount cannot be negative.");
        }
        if(category.empty() || desc.empty() || date.empty()){
            throw std::invalid_argument("String cannot be empty.");
        }

        this->id = id;
        this->amount = amount;
        this->category = category;
        this->description = desc;
        this->date = date;
    }

    int getId() const {
        return this->id;
    }
    
    double getAmount() const {
        return this->amount;
    }

    std::string getCategory() const {
        return this->category;
    }

    std::string getDesc() const {
        return this->description;
    }
    
    std::string getDate() const {
        return this->date;
    }


};