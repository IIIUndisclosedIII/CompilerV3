#pragma once
#include <span>

class File
{ };


class Directory : std::variant<File, std::map<std::string, Directory>>
{
	
};



int main()
{
	Directory r;
	std::get<1>(r)[std::string("w")] = File();
	return std::get<1>(r).size();

}