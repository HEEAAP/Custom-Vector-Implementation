#include <iostream>
#include <string>

#include "CustomVec.h"


int main() {
	Vector<std::string> vec;

	vec.pushBack("Hello");
	vec.pushBack("Junior");
	vec.pushBack("Developer");

	std::cout << "Vector size: " << vec.size() << "\n";
	std::cout << "First element: " << vec[0] << "\n";

	{
		Vector<std::string> vecCopy = vec;
		vecCopy[0] = "Changed";
		std::cout << "Copy[0]: " << vecCopy[0] << " | Original: " << vec[0] << "\n";
	} //vecCopy gets destroyed here as we go back out of scope

	//Test emplace back
	vec.emplaceBack(3, '*');

	std::cout << "Remaining elements: ";
	for (const auto& str : vec)
		std::cout << str << " ";
	std::cout << "\n";

	//Test pop
	vec.pop();
	vec.pop();

	std::cout << "Remaining elements: ";
	for (const auto& str : vec)
		std::cout << str << " ";
	std::cout << "\n";

	std::cout << "After pop, size: " << vec.size() << "\n";

	return 0;
}