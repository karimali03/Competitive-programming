// Send one query line and flush before reading a signed integer response.
// Return false on EOF or an invalid response. Interpret judge sentinels
// according to the problem before issuing another query.
bool try_ask(const string &s, int& response){
    cout<<"? "<<s<<endl;
    int ret;
    if (!(cin>>ret)) return false;
    response = ret;
    return true;
}

// Compatibility wrapper for protocols where a response is mandatory.
int ask(string s){
    int ret;
    if (!try_ask(s, ret)) throw runtime_error("interactive response missing or invalid");
    return ret;
}

// Emit ! x y, or ! -1 for protocols using that impossibility answer.
void ans(int x,int y){
  cout<<"! ";
  if(x == -1) cout<<x;
  else cout<<x<<" "<<y;
  cout<<endl;
}
