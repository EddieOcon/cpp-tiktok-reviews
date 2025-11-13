/*
Author: Eddie O'Con
Assignment: cpp-tiktok-reviews
Description: Allows users to add, search, and display reviews of TikTok trends or influencers, storing the data in a text file for persistence
*/

#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

const int MAX_REVIEWS = 100;
const string DATA_FILE = "tiktok_reviews.txt";

// Parallel arrays
string trends[MAX_REVIEWS];
int ratings[MAX_REVIEWS];
string reviewers[MAX_REVIEWS];
int reviewCount = 0;

string toLowerCase(const string &s) {
    string result = s;
    for (char &c : result) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

// Ratings
string getRatingMeaning(int rating) {
    if (rating >= 1 && rating <= 2) {
        return "Bad";
    } else if (rating >= 3 && rating <= 4) {
        return "Poor";
    } else if (rating >= 5 && rating <= 6) {
        return "Average (needs improvement)";
    } else if (rating >= 7 && rating <= 8) {
        return "Very Good";
    } else if (rating >= 9 && rating <= 10) {
        return "You are the bomb digity";
    } else {
        return "Unknown";
    }
}

// Load reviews 
void loadReviews() {
    ifstream inFile(DATA_FILE);
    if (!inFile) {
        // File does not exist yet – this is fine
        cout << "No existing review file found. Starting fresh.\n";
        return;
    }

    string line;
    reviewCount = 0;

    while (getline(inFile, line) && reviewCount < MAX_REVIEWS) {
        if (line.empty()) {
            continue;
        }

        // Expect format: <trend with spaces> <rating> <reviewer>
        // Example: Ice Bucket Challenge 8 Alice

        size_t lastSpace = line.rfind(' ');
        if (lastSpace == string::npos) {
            continue; // malformed line
        }
        string reviewer = line.substr(lastSpace + 1);

        string remaining = line.substr(0, lastSpace);

        size_t secondLastSpace = remaining.rfind(' ');
        if (secondLastSpace == string::npos) {
            continue; // malformed line
        }

        string ratingStr = remaining.substr(secondLastSpace + 1);
        string trend = remaining.substr(0, secondLastSpace);

        int rating = 0;
        try {
            rating = stoi(ratingStr);
        } catch (...) {
            continue; // skip bad line
        }

        trends[reviewCount] = trend;
        ratings[reviewCount] = rating;
        reviewers[reviewCount] = reviewer;
        reviewCount++;
    }

    inFile.close();
    cout << "Loaded " << reviewCount << " review(s) from file.\n";
}

// new reviews
void appendReviewToFile(const string &trend, int rating, const string &reviewer) {
    ofstream outFile(DATA_FILE, ios::app);
    if (!outFile) {
        cout << "Error: Could not open file for writing.\n";
        return;
    }

    outFile << trend << " " << rating << " " << reviewer << "\n";
    outFile.close();
}

// Display all reviews
void viewAllReviews() {
    if (reviewCount == 0) {
        cout << "\nNo reviews available.\n";
        return;
    }

    cout << "\nTikTok Trend/Influencer       Rating   Reviewer   Meaning\n";
    cout << "---------------------------------------------------------------\n";

    for (int i = 0; i < reviewCount; ++i) {
        cout << trends[i];

        // Basic spacing after trend name
        if (trends[i].length() < 24) {
            for (size_t s = trends[i].length(); s < 24; ++s) {
                cout << ' ';
            }
        } else {
            cout << ' ';
        }

        // Print rating and reviewer
        cout << ratings[i];

        // A little spacing between rating and reviewer
        if (ratings[i] < 10) {
            cout << "        ";
        } else {
            cout << "       ";
        }

        cout << reviewers[i];

        // Space before meaning
        cout << "   ";

        // Print meaning
        cout << getRatingMeaning(ratings[i]) << "\n";
    }
}

// find information on influencer
void searchReview() {
    if (reviewCount == 0) {
        cout << "\nNo reviews to search.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear leftover newline
    cout << "\nEnter trend/influencer name to search: ";
    string searchName;
    getline(cin, searchName);

    string searchLower = toLowerCase(searchName);
    bool found = false;

    for (int i = 0; i < reviewCount; ++i) {
        if (toLowerCase(trends[i]) == searchLower) {
            cout << "\nTrend:   " << trends[i] << "\n";
            cout << "Rating:  " << ratings[i] << "\n";
            cout << "Reviewer:" << reviewers[i] << "\n";
            cout << "Meaning: " << getRatingMeaning(ratings[i]) << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "\nNo review found for: " << searchName << "\n";
    }
}

// Add a new review
void addReview() {
    if (reviewCount >= MAX_REVIEWS) {
        cout << "\nCannot add more reviews (maximum reached).\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear leftover newline

    string trend;
    int rating;
    string reviewer;

    cout << "\nEnter trend/influencer name: ";
    getline(cin, trend);

    cout << "Enter rating (1-10): ";
    cin >> rating;
    while (cin.fail() || rating < 1 || rating > 10) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid rating. Enter a number between 1 and 10: ";
        cin >> rating;
    }

    cout << "Enter reviewer name (one word, e.g., John): ";
    cin >> reviewer;

    // Store in arrays
    trends[reviewCount] = trend;
    ratings[reviewCount] = rating;
    reviewers[reviewCount] = reviewer;
    reviewCount++;

    // Append to file for persistence
    appendReviewToFile(trend, rating, reviewer);

    cout << "\nReview added successfully.\n";
    cout << "Meaning: " << getRatingMeaning(rating) << "\n";
}

void showMenu() {
    cout << "\n=====================================\n";
    cout << "  Welcome to the TikTok Review Database\n";
    cout << "=====================================\n";
    cout << "1. View All Reviews\n";
    cout << "2. Search for a Trend/Influencer\n";
    cout << "3. Add a New Review\n";
    cout << "4. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    loadReviews();

    int choice = 0;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                viewAllReviews();
                break;
            case 2:
                searchReview();
                break;
            case 3:
                addReview();
                break;
            case 4:
                cout << "\nExiting program. Goodbye!\n";
                break;
            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 4);

    return 0;
}
