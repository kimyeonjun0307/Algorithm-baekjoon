#include <iostream>   
#include <vector>     
#include <array>      
#include <climits>    
#include <algorithm>  


int Apply(int a, int b, int op) {
    switch (op) {                
        case 0: return a + b;   
        case 1: return a - b;    
        case 2: return a * b;    
        default: return a / b;   
    }
}


void Dfs(const std::vector<int>& nums, std::array<int, 4>& ops,
         int idx, int cur, int& mx, int& mn) {
    if (idx == static_cast<int>(nums.size())) {  
        mx = std::max(mx, cur);   
        mn = std::min(mn, cur);   
        return;                  
    }
    for (int op = 0; op < 4; ++op) {   
        if (ops[op] == 0) continue;   
        --ops[op];                     
        Dfs(nums, ops, idx + 1,       
            Apply(cur, nums[idx], op), 
            mx, mn);
        ++ops[op];                     
    }
}

int main() {
    std::ios::sync_with_stdio(false); 
    std::cin.tie(nullptr);          

    int n;
    std::cin >> n;                  
    std::vector<int> nums(n);         
    for (int& x : nums) std::cin >> x;  
    std::array<int, 4> ops;        
     for (int& c : ops) std::cin >> c;  

    int mx = INT_MIN, mn = INT_MAX;  
    Dfs(nums, ops, 1, nums[0], mx, mn); 
    std::cout << mx << '\n' << mn << '\n'; 
}