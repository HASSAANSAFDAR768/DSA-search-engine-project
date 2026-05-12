# Mini-Google Search Engine

A working search engine built from scratch in C++ for our 3rd semester Data Structures and Algorithms Lab project at UET Taxila, built together with a team of 4. The whole idea was to take everything we had learned about data structures, queues, stacks, linked lists, hash sets, vectors, and put them all to use in one project that actually does something real instead of just sitting in a textbook example.

## What it does

You give it a starting URL and it goes out and crawls the web, downloading pages, cleaning them up, and indexing every word it finds. After that you can search any keyword and it tells you which pages contain that keyword and how many times. You can also open up any of the crawled pages inside a built in browser view, with proper back and forward navigation just like a normal browser.

The crawler uses curl to download pages so it works on actual live websites, not just static text files. The HTML cleaner strips out all the tags and gives you the readable text. The search results show which page the keyword appeared in and the frequency, so the most relevant pages bubble up naturally.

## How its built

This is where the project actually flexes the DSA concepts. Every piece of functionality is built on a specific data structure that fits the problem.

The web crawler uses a queue for BFS traversal. It starts with a seed URL, downloads it, extracts all the links from the page, and pushes them into the queue to crawl next. A set keeps track of visited URLs so we never crawl the same page twice, which gives us fast lookups instead of linear scans through a list.

The inverted index is the heart of the search functionality. Its built as a linked list of keyword nodes, where each keyword node points to its own linked list of page nodes. Each page node holds the page ID and how many times that keyword appeared on that page. Searching for a word means finding the keyword node, then walking through its page list to return all matches. Two layers of custom linked lists, no STL shortcuts.

The browser back and forward feature is built on two stacks, classic DSA textbook problem. Every time you visit a new page, the current page gets pushed onto the back stack. Hit back and it pops off the back stack and pushes the current onto the forward stack. Hit a new link and the forward stack clears, just like real browsers do.

The page database is a vector of WebPage structs holding the id, url, and cleaned content. Everything ties together through the SearchEngine class which owns the crawler, the index, the browser, and the menu loop.

## How to run it

Open the project in Visual Studio, make sure curl.exe is accessible (it ships with modern Windows), build and run. The program launches with an intro screen, then drops you into a dashboard menu where you can crawl a new site, search globally for a keyword, open any indexed page in the browser view, or navigate back and forward through your history.

Try crawling something small first like a Wikipedia article URL so you can see the crawler in action without waiting forever.

## Tech

Language is C++, IDE was Visual Studio. Uses curl through system calls for the actual HTTP downloads, and the Windows API (SetConsoleTextAttribute) for the colored console output that makes the UI look less like raw black and white terminal text.

## Notes

A lot of the design decisions here were driven by the requirement to actually use the data structures we had learned that semester, so even where the STL has a perfectly good alternative we built our own version. The inverted index could have been a hash map and it would have been faster, but writing it as a linked list of linked lists taught us how the underlying structure actually works.

Things that could be improved if I revisited it now would be using proper HTTP libraries instead of shelling out to curl, hashing the inverted index keys for O(1) lookups, and adding ranking based on something smarter than just frequency. But for what it was, a semester project meant to demonstrate real understanding of data structures, it does its job and was honestly one of the most fun projects I have built so far.
