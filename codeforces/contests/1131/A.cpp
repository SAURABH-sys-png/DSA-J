#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vi vector<int>
#define hmpii unordered_map<int,int>
using u32 = unsigned int;


void solve(){
  int n,m;
  cin >> n>>m;
  string numerator,dneo;
  
  cin >> numerator >> dneo;

  hmpii nume;
  for(auto&ch : numerator)nume[ch]++;

  for(auto&ch:dneo){
    if(nume.find(ch)!=nume.end())nume[ch]--;
    else {
      cout << "NO" << '\n';return;
    }
  }

  for(auto& [key,val]:nume){
    if(val<0 || ((key!='s' && key!='i' && key!='x')  && val>0)){cout << "NO" << '\n';return;}
    else if(val==0)continue;
  }

  if(nume.find('s')!=nume.end()&&nume.find('i')!=nume.end()&&nume.find('x')!=nume.end()&&nume['s']==1&&nume['i']==1&&nume['x']==1){
    cout<<"YES" << '\n';return;
  }
  cout<<"NO"<<'\n';
  return;

  

}

int main(){
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t;cin >> t;
  while(t--)solve();
  return 0;
}
