class Solution {
public:
    int secondHighest(string s) {
        int maxi1 = -1;
        for(int i = 0;i<s.size();i++){
            if(isdigit(s[i])) maxi1 = max(maxi1,s[i] - '0');
        }
        cout<<"maxi1: "<<maxi1<<endl;
        if(maxi1 == -1) return maxi1;
        int maxi2 = -1;
        for(int i = 0;i<s.size();i++){
            if(isdigit(s[i]) && s[i]-'0' != maxi1) maxi2 = max(maxi2, s[i] - '0');
        }
        cout<<"maxi2: "<<maxi2<<endl;
        return maxi2;
    }
};