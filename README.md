# Explainable Text Search Engine (C++)

A lightweight, explainable text search engine implemented in C++ using an inverted index.
It supports keyword-based search, document ranking, and transparent explanations.

## Features

- Inverted index for fast lookup
- Term-frequency based ranking
- Explainable search results
- File-based document ingestion

## How It Works

The engine first reads every document and builds an **inverted index** — a hash map where each word points to the list of documents it appears in, along with how many times it occurs in each one. This means that instead of scanning every document for every search, the program can jump straight to the relevant documents in close to constant time per word.

When a user enters a query, each query word is looked up in the index and the frequency counts from every matching document are summed to produce a relevance **score**. Documents are then sorted in descending order of this score, so the most relevant document appears first.

What makes this engine **explainable** is the final step: instead of just returning a ranked list, it shows exactly *which* query words matched each document and *how many times* each one occurred — so the user can see the reasoning behind every result rather than trusting a black-box score.

## Concepts Used

- Hash Maps (`unordered_map`)
- Inverted Index
- String Processing
- Sorting & Ranking
- File Handling in C++

## Project Structure

```
Explainable-Text-Search-Engine/
├── main.cpp
├── documents/
│   ├── doc1.txt
│   ├── doc2.txt
│   ├── doc3.txt
│   ├── doc4.txt
│   └── doc5.txt
├── screenshots/
│   └── sample_run.png
└── README.md
```

## How to Run

```
g++ main.cpp -o search.exe
search.exe
```

## Example Query

```
python machine
```

## Sample Output

![Sample Run](screenshots/sample_run.png)
