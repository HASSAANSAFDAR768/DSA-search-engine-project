#include "SearchEngine.h"
#include "CrawlerUtils.h"
#include "GUIHelper.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <limits>
#include <windows.h>
#include <cctype>

using namespace std;

SearchEngine::SearchEngine() : pageCounter(1) {}

void SearchEngine::startCrawling(string seedUrl, int maxPages) {
    while (!urlQueue.empty()) urlQueue.pop();
    visitedUrls.clear();
    database.clear();
    pageCounter = 1;

    urlQueue.push(seedUrl);
    visitedUrls.insert(seedUrl);

    int pagesCrawled = 0;

    drawHeader("SYSTEM CRAWLING");
    cout << "Seed: " << seedUrl << endl;
    drawLine();

    while (!urlQueue.empty() && pagesCrawled < maxPages) {
        string currentUrl = urlQueue.front();
        urlQueue.pop();

        string rawHtml = downloadUrl(currentUrl);
        if (rawHtml == "ERROR" || rawHtml.empty()) continue;

        string cleanText = cleanHtml(rawHtml);
        WebPage newPage = { pageCounter, currentUrl, cleanText };
        database.push_back(newPage);

        stringstream ss(cleanText);
        string word;
        while (ss >> word) {
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }), word.end());

            transform(word.begin(), word.end(), word.begin(), ::tolower);

            if (word.length() > 2)
                index.addWord(word, pageCounter);
        }

        setColor(10);
        cout << "   [+] Indexed Page ID: " << pageCounter << endl;
        setColor(7);

        pageCounter++;
        pagesCrawled++;

        vector<string> newLinks = extractLinks(rawHtml, currentUrl);
        for (const string& link : newLinks) {
            if (visitedUrls.find(link) == visitedUrls.end()) {
                visitedUrls.insert(link);
                urlQueue.push(link);
            }
        }
    }

    cout << "\n[BFS] Crawling Complete. Press Enter...";
    cin.get();
}

int SearchEngine::getValidInput() {
    int choice;
    while (true) {
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            setColor(12);
            cout << "Invalid input! Enter a number: ";
            setColor(7);
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
    }
}

void SearchEngine::handleMenu() {
    int choice;
    do {
        drawHeader("MINI-GOOGLE DASHBOARD");
        cout << "Current: ";
        setColor(11);
        cout << browser.getCurrentUrl() << endl;
        setColor(7);
        drawLine();

        cout << " [1] Global Search\n";
        cout << " [2] Crawl New Website\n";
        cout << " [3] View Pages\n";
        cout << " [4] Go Back\n";
        cout << " [5] Go Forward\n";
        cout << " [6] Exit\n";
        drawLine();
        cout << "Enter selection >> ";

        choice = getValidInput();

        switch (choice) {
        case 1: {
            if (database.empty()) {
                cout << "\n[!] Database empty. Use Option 2 first!\n";
                Sleep(2000);
            } else {
                drawHeader("GLOBAL SEARCH");
                cout << "Enter keyword >> ";
                string query;
                getline(cin, query);
                transform(query.begin(), query.end(), query.begin(), ::tolower);
                displayKeywordIndex(query);
                cout << "\nPress Enter to return...";
                cin.get();
            }
            break;
        }
        case 2: {
            cout << "Enter URL to Crawl: ";
            string url;
            getline(cin, url);
            startCrawling(url);   
            break;
        }
        case 3:
            showPagesAndSearch();
            break;
        case 4:
            browser.goBack();
            break;
        case 5:
            browser.goForward();
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice.\n";
            Sleep(1000);
        }
    } while (choice != 6);
}

void SearchEngine::showPagesAndSearch() {
    if (database.empty()) {
        cout << "\n[!] Database empty.\n";
        Sleep(1000);
        return;
    }

    drawHeader("INDEXED PAGES");
    for (size_t i = 0; i < database.size(); i++) {
        cout << " [" << i + 1 << "] " << database[i].url << endl;
    }
    drawLine();
    cout << "Select page # (0 to cancel) >> ";

    int pageChoice = getValidInput();
    if (pageChoice > 0 && pageChoice <= (int)database.size()) {
        WebPage& wp = database[pageChoice - 1];
        browser.visit(wp.url, wp.cleanContent);
    }
}

void SearchEngine::displayKeywordIndex(string query) {
    cout << "\nResults for '";
    setColor(14);
    cout << query;
    setColor(7);
    cout << "':\n";

    PageNode* results = index.getSearchResults(query);
    if (!results) {
        setColor(12);
        cout << "X No matches found.\n";
        setColor(7);
        return;
    }

    while (results) {
        string url = "Unknown";
        for (const auto& page : database) {
            if (page.id == results->pageId) {
                url = page.url;
                break;
            }
        }
        cout << " > Found in: " << url
             << " (Freq: " << results->frequency << ")\n";
        results = results->next;
    }
}
