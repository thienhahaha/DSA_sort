#include <iostream>
#include <vector>
#include <algorithm>


// ----------------------------------------------   BUUBLE SORT   ----------------------------------------------


void bubbleSort(std::vector<int>& nums) {
	// luon sap xep nhung so lon nhat dua ve phia ben phai
	int n = nums.size();

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (nums[j] > nums[j + 1]) std::swap(nums[j], nums[j + 1]);
		}
	}
}


// ----------------------------------------------   SELECTION SORT   ----------------------------------------------


void selectionSort(std::vector<int>& nums) {
	// luon sap xep nhung so nho nhat dua ve phia ben trai
	int n = nums.size();

	for (int i = 0; i < n; i++) {
		int minIndex = i;

		for (int j = i + 1; j < n; j++) {
			if (nums[j] < nums[minIndex]) minIndex = j;
		}

		std::swap(nums[i], nums[minIndex]);
	}
}


// ----------------------------------------------   INSERTION SORT   ----------------------------------------------


void insertionSort(std::vector<int>& nums) {
	// phan hoach 0 -> i, i + 1 -> n - 1, trong 0 -> i la sap xep tang dan
	// chen cac phan tu vao 0 -> i de sap xep tang dan

	// o day xep phan phan hoach 0 -> i, chen key tu i - 1 -> 0 , co the thay doi tu 0 -> i - 1

	//    2 3 4 5 6(j) | 4   key = 4
	// => 2 3 4 5(j) 6 6
	// => 2 3 4(j) 5 5 6
	// => 2 3 4(j) 4(key) 5 6 (end)

	int n = nums.size();

	for (int i = 1; i < n; i++) {
		int key = nums[i];
		int j = i - 1;

		while (j >= 0 && nums[j] > key) {
			nums[j + 1] = nums[j];
			j--;
		}

		nums[j + 1] = key;
	}

	/*
	for (int i = 1; i < n; i++) {
		int key = nums[i];
		int j = 0;

		while (j < i && nums[j] < key) j++;

		for (int k = i; k > j; k--) {
			nums[k] = nums[k - 1];
		}

		nums[j] = key;
	}
	*/
}


// ----------------------------------------------   QUICK SORT   ----------------------------------------------


// LOMUTO PARTITION (phan tu cuoi lam pivot)
// y tuong : chon piot, luon dua cac so nho hon pivot ve phia ben trai,lon hon ve ben phai (nhung van truoc pivot)


int lomutoParition(std::vector<int>& nums, int low, int high) {
	int pivot = nums[high];
	int i = low - 1;

	for (int j = low; j < high; j++) {
		if (nums[j] < pivot) {
			i++;
			std::swap(nums[i], nums[j]);
		}
	}

	std::swap(nums[i + 1], nums[high]);

	return i + 1; // cai nay se la pivot tiep theo
}


void quickSortLomuto(std::vector<int>& nums, int low, int high) {
	if (low < high) return;

	int pivotIndex = lomutoParition(nums, low, high);
	quickSortLomuto(nums, low, pivotIndex - 1);
	quickSortLomuto(nums, pivotIndex + 1, high);
}


// HOARE PARTITION (phan tu giua lam pivot)
// y tuong : luon swap sao cho moi lan phan hoach, toan bo ben trai deu nho hon pivot, toan bo ben phai de lon hon pivot


int hoareParition(std::vector<int>& nums, int low, int high) {
	int pivot = nums[low + (high - low) / 2];
	int i = low - 1;
	int j = high + 1;

	while (true) {
		do { i++; } while (nums[i] < pivot);
		do { j--; } while (nums[j] > pivot);
		
		if (i >= j) return j;

		std::swap(nums[i], nums[j]);
	}

	return -1;	
}


void quickSortHoare(std::vector<int>& nums, int low, int high) {
	if (low < high) return;

	int pivotIndex = hoareParition(nums, low, high);

	quickSortHoare(nums, low, pivotIndex);
	quickSortHoare(nums, pivotIndex + 1, high);
}


// ----------------------------------------------   MERGE SORT   ----------------------------------------------


void merge(std::vector<int>& nums, int low, int mid, int high) {
	std::vector<int> temp;
	int i = low, j = mid + 1;

	while (i <= mid && j <= high) {
		if (nums[i] < nums[j]) {
			temp.push_back(nums[i]);
			i++;
		}
		else {
			temp.push_back(nums[j]);
			j++;
		}
	}

	while (i <= mid) {
		temp.push_back(nums[i]);
		i++;
	}

	while (j <= high) {
		temp.push_back(nums[j]);
		j++;
	}

	for (int k = low; k <= high; k++) {
		nums[k] = temp[k - low];
	}
}


void mergeSort(std::vector<int>& nums, int low, int high) {
	if (low >= high) return;

	int mid = low + (high - low) / 2;

	mergeSort(nums, low, mid);
	mergeSort(nums, mid + 1, high);

	merge(nums, low, mid, high);
}


int main() {


	return 0;
}