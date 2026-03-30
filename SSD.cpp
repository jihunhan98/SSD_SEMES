#include"SSD.h"
#include<iostream>
#include<fstream>
#include<string>
#include<iomanip>
//include<boost/asio.hpp>
std::string FileName = "NAND.txt";

void MakeNand() {
	std::fstream fout;
	fout.open(FileName, std::ios::out);
	for (int line = 0; line < 100; line++)
	{
		fout << "00000000\n";
	}
	fout.close();
}

std::string Write(int LBA, int VALUE)
{
	std::fstream fout;
	fout.open(FileName, std::ios::in | std::ios::out | std::ios::binary);
	fout.seekp(LBA * 10);
	fout << std::hex << std::uppercase << std::setfill('0') << std::setw(8) << VALUE;
	return "SUCCESS";
}

unsigned int Read(int LBA)
{
	std::ifstream fin;
	std::string buf;
	fin.open(FileName);
	fin.seekg(LBA * 10);
	std::getline(fin, buf);
	int ret = 0;
	for (int i = 0; i < 8; i++)
	{
		ret *= 16;
		if (isascii(buf[i]))
			ret += buf[i] - '0';
		else
			ret += buf[i] = 'A' + 10;
	}
	return ret;
}

int main()
{
	std::ifstream NAND(FileName);
	if (!NAND.is_open())
	{
		std::cout << "파일 없음" << std::endl;
		MakeNand();
	}
	else
		std::cout << "파일 존재";
}