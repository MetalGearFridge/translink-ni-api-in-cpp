#include <iostream>
#include "restincurl/restincurl.h"

using namespace std;
using namespace restincurl;

void fetchGoogleViaHTTPSyncRequest();
void fetchGoogleViaHTTPasyncRequest();

int main(){
    cout << "Hello, from open-data-api! but also look we're importing restincurl now\n Please provide y/n to synchronous, otherwise if n async\n";
    string userInput;
    cin >> userInput;
    if(userInput == "y"){
        cout << "Your input was YES - running synchronus google fetch code thing \n";
        fetchGoogleViaHTTPSyncRequest();
    }
    else if(userInput == "n"){
        cout << "Your input was NO - running synchronus google fetch code thing \n";
        fetchGoogleViaHTTPasyncRequest();
    }
    else{
        exit(1);
    }
}

void fetchGoogleViaHTTPSyncRequest(){
    string url = "https://google.com";

    Client client; //this is an instance of the curl client, re-exported from restincurl(???)

    client.Build()->Get(url)
                    .Option(CURLOPT_FOLLOWLOCATION, 1l)
                    .WithCompletion([&](const Result& result){
                        clog << "In callback! HTTP result code was " << result.http_response_code << endl
                             << "Body size was " << result.body.size() << " bytes." << endl 
                             << "Body: " << endl << result.body << endl;
                    }).ExecuteSynchronous();
}

void fetchGoogleViaHTTPasyncRequest(){
    string url = "https://google.com";

    Client client; //this is an instance of the curl client, re-exported from restincurl(???)

    client.Build()->Get(url)
                    .Option(CURLOPT_FOLLOWLOCATION, 1l)
                    .WithCompletion([&](const Result& result){
                        clog << "In callback! HTTP result code was " << result.http_response_code << endl
                             << "Body size was " << result.body.size() << " bytes." << endl 
                             << "Body: " << endl << result.body << endl;
                    }).Execute();
                    
    client.CloseWhenFinished();
    client.WaitForFinish();
}
