//Fast calculations. Essentially Calculations x100 from Brain Age, but it only ends when EOF is reached.
//Use this software however you like. Credit is appreciated, but not required.

#include <chrono>
#include <vector>
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <thread>

void sleep() {std::this_thread::sleep_for(std::chrono::seconds(1));}
void shortDelay() {std::this_thread::sleep_for(std::chrono::milliseconds(80));}
bool isFull() {return !std::cin.eof() && std::cin.peek() != '\n';}
void clearAll() {std::cin.clear();
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int frando() {
return (std::rand() % 19); 
}

int srando(int& first, char chop) {
if (chop == '+') {
if (first > 9) {
int set = 19-first; return std::rand()%set;
}
else {
return std::rand()%10;
}
}
else if (chop == '-') { 
first++;
if (first > 9) {
return std::rand()%10;
}

else {
return (std::rand() % (first+1));
}
}
else if (chop == '*') {
return std::rand()%10;
}
else {
if (first == 0) {
do { 
first = std::rand()%10;
} while (first == 0);
}
int mult = 1+(std::rand()%9);
first *= mult;
return mult;
}
}


char getOp(int first) {
int test{};
if (first > 9) {
test = std::rand()%2;
if (test) return '+';
else return '-';
}
else {
test = std::rand()%4;
switch (test) {
case(0): return '+';
case(1): return '-';
case(2): return '*';
case(3): return '/';
default: return '?';
}

}

}

int answer(int first, int second, char op) {
switch(op) {
case('+'): return first+second;
case('-'): return first-second;
case('*'): return first*second;
case('/'): return first/second;
default: return 0;
}

}

int problemCount(int level) {
return 0;
}

void setLevel (int& tlevel) {
tlevel = 2;
}

int main() {
std::srand(std::time({}));
std::vector<int> first {};
std::vector<int> second {};
std::vector<char> op {};
std::vector<int> third {};
int level{}; 
int ans{};
int correct{};
double percent {};

setLevel(level);

int problem{};

while(true) {


for (int i = 0; i < level; i++) {
first.push_back(frando());
op.push_back(getOp(first[i]));
second.push_back(srando(first[i],op[i]));
third.push_back(answer(first[i], second[i], op[i]));
}

std::cout << "Allocation complete\n\n";
std::cout << "Enter the answer that is " << (level-1) << " problems back.\n";
sleep();
for (int i = 0; i < (level-1); i++) {
std::cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
std::cout << first[i] << ' ' << op[i] << ' ' << second[i];
std::cout.flush();
sleep();
}

while(!std::cin.eof()) {
std::cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
std::cout << first[level-1] << ' ' << op[level-1] << ' ' << second[level-1] << " = ";
std::cin >> ans; 
if (isFull()) {std::cout << "integers only\n"; clearAll();}
else if(ans == third[0]) {std::cout << "yep\n"; ++correct;}
else std::cout << "nope\n";
++problem;
first.erase(first.begin()); op.erase(op.begin()); second.erase(second.begin()); third.erase(third.begin());
first.push_back(frando());
op.push_back(getOp(first[level-1]));
second.push_back(srando(first[level-1],op[level-1]));
third.push_back(answer(first[level-1], second[level-1], op[level-1]));
}
std::cout << "\nComplete\n";
std::cout << correct << " out of " << problem << " correct\n";
percent = static_cast<double>(correct)/static_cast<double>(problem); correct = 0;
std::cout << "Percent correct: " << percent*100 << "\n\n";
first.clear(), second.clear(), third.clear(), op.clear(); break;
}
std::cout << "Training complete\n";
}
