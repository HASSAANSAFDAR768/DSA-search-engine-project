#include "CrawlerUtils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>

string cleanHtml(string rawHtml) {
    string text = "";
    bool insideTag = false;
    for (size_t i = 0; i < rawHtml.length(); i++) {
        if (rawHtml[i] == '<') { insideTag = true; continue; }
        if (rawHtml[i] == '>') { insideTag = false; text += ' '; continue; }
        if (!insideTag) text += rawHtml[i];
    }
    return text;
}

vector<string> extractLinks(string html, string baseUrl) {
    vector<string> links;
    string searchStr = "href=\"http"; 
    size_t pos = 0;
    while ((pos = html.find(searchStr, pos)) != string::npos) {
        size_t startQuote = pos + 6;
        size_t endQuote = html.find("\"", startQuote);
        if (endQuote != string::npos) {
            links.push_back(html.substr(startQuote, endQuote - startQuote));
        }
        pos = endQuote;
    }
    return links;
}

string downloadUrl(string url) {
    cout << "   -> Downloading: " << url << "..." << endl;
    remove("temp_crawl.txt"); 
    string command = "curl.exe -s -L -m 5 \"" + url + "\" -o temp_crawl.txt";
    int result = system(command.c_str());
    if (result != 0) return "ERROR";
    
    ifstream file("temp_crawl.txt");
    if (!file.is_open()) return "ERROR";
    
    stringstream buffer;
    buffer << file.rdbuf();
    file.close(); 
    return buffer.str();
}