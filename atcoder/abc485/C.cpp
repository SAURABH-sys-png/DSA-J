#include <bits/stdc++.h>
using namespace std;



int main(){
	int n;
	cin >> n;
	vector<int> arr(n);
	for(auto&x:arr)cin >> x;

	int prev = -1;
	int curr = -1;

	vector<int> ans(n);
	for(int i = 0;i<n;i++){
		curr = arr[i];
		if(prev==-1){
			for(int j = 1;j<n;j++){
				if(arr[j] != curr){ans[i] = arr[j];prev = ans[i];continue;}
			}
		}

	}
}
