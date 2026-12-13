#include <iostream>
#include <fstream>
#include <random>
#include <list>
#include <chrono>
#include <string>

using namespace std;
const int N = 1000;


void best_case(list<int>&lst)
{
	int i = 0;
	for (auto it = lst.begin(); it !=lst.end(); it++) { *it = i++; }
}

void worst_case(list<int>& lst,int n)
{
	int i = n - 1;
	for (auto it = lst.begin(); it != lst.end(); it++) {  *it= i--; }
}

void average_case(list<int>& lst, uniform_int_distribution<int>&dist, mt19937& gen)
{
	for (auto it = lst.begin(); it != lst.end(); it++) { *it = dist(gen); }
}

void bubble_sort_optimized(list<int>& lst)
{
	auto last1 = --lst.end(), last2 = last1;
	for (auto it1 = lst.begin(); it1 != last1; it1++) {
		bool swapped = false;
		for (auto it2 = lst.begin(); it2 != last2; it2++) {
			auto temp = it2;
			if (*it2 > *(++temp)) {
				swap(*it2, *temp);
				swapped = true;
			}
		}
		last2--;
		if (!swapped) {break;}
	}
}

void merge(list<int>&left, list<int>& right, list<int>& lst )
{
	auto it1 = left.begin(), it2 = right.begin();
	auto end1 = left.end(), end2 = right.end();

	while (it1 !=end1 && it2 !=end2) {
		if (*it1 <= *it2) { lst.splice(lst.end(), left, it1++); }
		else { lst.splice(lst.end(), right, it2++); }
	}

	lst.splice(lst.end(), left); 
	lst.splice(lst.end(), right);
}

void merge_sort(list<int>& lst, int n)
{
	if (n <2) {return;}
	
	int new_size = n / 2;
	auto mid = lst.begin();
	for (int i = 0;i < new_size;i++) { mid++; }

	list<int> left, right;
	left.splice(left.end(), lst, lst.begin(), mid);
	right.splice(right.end(), lst);
	merge_sort(left,new_size);
	merge_sort(right, n-new_size);

	merge(left,right,lst);
}

void is_sorted(list<int>& lst)
{
	auto last = --lst.end();
	for (auto it = lst.begin(); it != last; it++)
	{
		auto temp = it;
		if (*it > *(++temp)) {throw runtime_error("List is not sorted!");}
	}
}

void add_to_file(vector<double>& time,int n, string type, ofstream& file)
{
	file << type << ";" << n << ";";
	for (size_t k = 0; k < time.size(); k++) {
		string s = to_string(time[k]);
		replace(s.begin(), s.end(), '.', ',');
		file << s << ";";
	}
	file << "\n";
}

int main()
{

	ofstream file("results.csv");
	file << "type;size;bubble;merge;builtin\n";
	int list_lengths[] = { 10, 50, 100, 250, 500, 1000, 2000, 5000 };
	uniform_int_distribution<int> dist(0, 10000);
	random_device rd;
	mt19937 gen(rd());

	for (int i = 0; i < 8; i++)
	{
		int n = list_lengths[i];
		list<int>lst_1(n);
		list<int>lst_2(n);
		list<int>lst_3(n);
		vector<double> time(3, 0);

		for (int j = 0; j < N; j++)
		{
			average_case(lst_1, dist,gen);
			lst_2 = lst_1; lst_3 = lst_1;

			auto start_bubble =chrono::high_resolution_clock::now();
			bubble_sort_optimized(lst_1);
			auto finish_bubble = chrono::high_resolution_clock::now();
	
			auto start_merge = chrono::high_resolution_clock::now();
			merge_sort(lst_2,n);
			auto finish_merge = chrono::high_resolution_clock::now();

			auto start_builtin = chrono::high_resolution_clock::now();
			lst_3.sort();
			auto finish_builtin = chrono::high_resolution_clock::now();

			time[0] += chrono::duration<double, std::micro>(finish_bubble - start_bubble).count();
			time[1] += chrono::duration<double, std::micro>(finish_merge - start_merge).count();
			time[2] += chrono::duration<double, std::micro>(finish_builtin - start_builtin).count();
			is_sorted(lst_1);
			is_sorted(lst_2);
			is_sorted(lst_3);
		}
		for (int i = 0;i < 3;i++) { time[i] /= N; }

		add_to_file(time, n, "average", file);

		best_case(lst_1);
		lst_2 = lst_1; lst_3 = lst_1;

		auto start_bubble = chrono::high_resolution_clock::now();
		bubble_sort_optimized(lst_1);
		auto finish_bubble = chrono::high_resolution_clock::now();

		auto start_merge = chrono::high_resolution_clock::now();
		merge_sort(lst_2, n);
		auto finish_merge = chrono::high_resolution_clock::now();

		auto start_builtin = chrono::high_resolution_clock::now();
		lst_3.sort();
		auto finish_builtin = chrono::high_resolution_clock::now();

		time[0] = chrono::duration<double, std::micro>(finish_bubble - start_bubble).count();
		time[1] = chrono::duration<double, std::micro>(finish_merge - start_merge).count();
		time[2] = chrono::duration<double, std::micro>(finish_builtin - start_builtin).count();

		is_sorted(lst_1);
		is_sorted(lst_2);
		is_sorted(lst_3);
		add_to_file(time, n, "best", file);

		worst_case(lst_1, n);
		lst_2 = lst_1; lst_3 = lst_1;

		start_bubble = chrono::high_resolution_clock::now();
		bubble_sort_optimized(lst_1);
		finish_bubble = chrono::high_resolution_clock::now();

		start_merge = chrono::high_resolution_clock::now();
		merge_sort(lst_2, n);
		finish_merge = chrono::high_resolution_clock::now();

		start_builtin = chrono::high_resolution_clock::now();
		lst_3.sort();
		finish_builtin = chrono::high_resolution_clock::now();

		time[0] = chrono::duration<double, std::micro>(finish_bubble - start_bubble).count();
		time[1] = chrono::duration<double, std::micro>(finish_merge - start_merge).count();
		time[2] = chrono::duration<double, std::micro>(finish_builtin - start_builtin).count();

		is_sorted(lst_1);
		is_sorted(lst_2);
		is_sorted(lst_3);
		add_to_file(time, n, "worst", file);

	}
	file.close();
	return 0;
}