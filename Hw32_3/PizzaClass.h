#pragma once
#include <fstream>
#include <string>
#include <vector>
#include"SQL/sqlite3.h"



class Pizza {
private:
	std::vector<std::string> toppings;
	sqlite3* db;
public:
	Pizza(sqlite3* db, std::vector<std::string> toppings) {
		this->db = db;
		this->toppings = toppings;
	}

	~Pizza() {
		toppings.clear();
	}
};