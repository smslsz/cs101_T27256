#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

int main(){
    int n;
    int ssize=0;
    int bsize=0;
    cin>>n;
    string op;
    queue<int> q;
    unordered_map<int,int> waittodel;
    priority_queue<int> pqsmall;//储存小元素
    priority_queue<int, vector<int>, greater<int>> pqbig;//储存大元素
    auto cleansmall=[&]() {
        while(!pqsmall.empty()){    
            int k=pqsmall.top();
            if(waittodel.count(k)&&waittodel[k]>0){
                waittodel[k]--;
                if(waittodel[k]==0) waittodel.erase(k);
                pqsmall.pop();
            } else{break;}
        }
    };
    auto cleanbig=[&]() {
        while(!pqbig.empty()){    
            int k=pqbig.top();
            if(waittodel.count(k)&&waittodel[k]>0){
                waittodel[k]--;
                if(waittodel[k]==0) waittodel.erase(k);
                pqbig.pop();
            } else{break;}
        }
    };
    auto balance=[&]() {
        cleansmall();
        cleanbig();
        if(ssize>bsize+1){
            pqbig.push(pqsmall.top());
            pqsmall.pop();
            ssize--;
            bsize++;
        } else if(bsize>ssize+1){
            pqsmall.push(pqbig.top());
            pqbig.pop();
            bsize--;
            ssize++;
        }
        cleansmall();
        cleanbig();
    };
    for(int i=0;i<n;i++){
        cin>>op;
        if(op=="add"){
            int a;
            cin>>a;
            q.push(a);
            balance();
            balance();
            if(pqsmall.empty()||a<=pqsmall.top()){
                pqsmall.push(a);
                ssize++;
            }else {pqbig.push(a);bsize++;}
            balance();
            balance();
        }
        if(op=="del"){
            int todel=q.front();
            q.pop();
            waittodel[todel]++;
            balance();
            balance();
            if(todel<=pqsmall.top()){ssize--;}
            else bsize--;
            balance();
            balance();
        }
        if(op=="query"){
            balance();
            balance();
            if((ssize+bsize)%2==1){
                cout<<(ssize>bsize ? pqsmall.top():pqbig.top())<<'\n';
            }else{
                int ans=pqbig.top()+pqsmall.top();
                if(ans%2==0){cout<<ans/2<<'\n';}
                else {cout<<ans/2<<".5"<<'\n';}
            }
        }
    }
    return 0;
}