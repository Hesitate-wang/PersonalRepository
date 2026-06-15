#include<bits/stdc++.h>
using namespace std;

int minJumps(vector<int> &arr){
    int n = arr.size();
    if(n == 1){
        return 0;
    }
    if(arr[0] == arr[n - 1]){
        return 1;
    }
    unordered_map<int, vector<int>> value2idx;
    for(int i = 0; i < n; i++){
        value2idx[arr[i]].push_back(i);
    }
    queue<int> ue;
    vector<int> vis(n, 0);
    vis[0] = 1;
    ue.push(0);
    int step = 0;
    while(!ue.empty()){
        int size = ue.size();
        while(size--){
            int cur = ue.front();
            ue.pop();
            if(cur == n - 1){
                return step;
            }
            for(int idx : value2idx[arr[cur]]){
                //skip same value
                if(idx != cur && vis[idx] == 0){
                    ue.push(idx);
                    vis[idx] = 1;
                }
            }
            value2idx[arr[cur]].clear();
            //skip right and left
            if(cur + 1 < n && vis[cur + 1] == 0){
                ue.push(cur + 1);
                vis[cur + 1] = 1;
            }
            if(cur - 1 >= 0 && vis[cur - 1] == 0){
                ue.push(cur - 1);
                vis[cur - 1] = 1;
            }
        }
        step++;

    }
    return step;
}

int getCommon(vector<int>& nums1, vector<int>& nums2) {
    int n1 = nums1.size();
    int n2 = nums2.size();
    int i = 0, j = 0;
    while(i < n1 && j < n2){
        if(nums1[i] == nums2[j]){
            return nums1[i];
        }
        else if(nums1[i] < nums2[j]){
            i++;
        }
        else{
            j++;
        }
    }
    return -1;
}