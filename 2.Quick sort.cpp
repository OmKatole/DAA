#include <iostream>        // For input/output (cout, cin)
#include <vector>         // For dynamic arrays (vector)
#include <string>        // For string like char
using namespace std;

// -----------------------------------------------
// Class: Movie
// Used to store movie details like title, rating, year, and watch time
// -----------------------------------------------
class Movie {
public:
    string title;       // Movie title
    double imdbRating;  // IMDB rating of the movie
    int releaseYear;    // Year the movie was released
    long long watchTime;// Duration of the movie in minutes

    // Parameterized constructor to initialize movie details
    Movie(string t, double r, int y, long long w) {
        title = t;
        imdbRating = r;
        releaseYear = y;
        watchTime = w;
    }
};

// -----------------------------------------------
// Class: QuickSort
// Implements Quick Sort algorithm to sort movies based on user choice
// -----------------------------------------------
class QuickSort {
public:

    // Partition function divides the array into two halves
    // It chooses a pivot and arranges elements smaller than pivot on left
    // and greater ones on right, depending on sorting criteria (choice)
    int partition(vector<Movie>& arr, int low, int high, int choice) {
        Movie pivot = arr[low]; // Choose first element as pivot
        int i = low + 1;
        int j = high;

        while (true) {
            // Move i to the right while arr[i] < pivot
            while (i <= high && compare(arr[i], pivot, choice))
                i++;
            // Move j to the left while pivot < arr[j]
            while (j >= low && compare(pivot, arr[j], choice))
                j--;

            // If i and j haven't crossed, swap elements
            if (i < j)
                swap(arr[i], arr[j]);
            else
                break;
        }
        // Place pivot in its correct position
        swap(arr[low], arr[j]);
        return j; // Return pivot index
    }

    // Recursive QuickSort function
    void quickSort(vector<Movie>& arr, int low, int high, int choice) {
        if (low < high) {
            // Find partition point
            int p = partition(arr, low, high, choice);

            // Recursively sort elements before and after partition
            quickSort(arr, low, p - 1, choice);
            quickSort(arr, p + 1, high, choice);
        }
    }

    // Comparison function — defines sorting criteria
    // choice = 1 ? sort by rating
    // choice = 2 ? sort by release year
    // choice = 3 ? sort by watch time
    bool compare(Movie& a, Movie& b, int choice) {
        if (choice == 1) return a.imdbRating < b.imdbRating;
        if (choice == 2) return a.releaseYear < b.releaseYear;
        if (choice == 3) return a.watchTime < b.watchTime;
        // default comparison (by watch time)
        return a.watchTime < b.watchTime;
    }
};

// -----------------------------------------------
// Main function
// -----------------------------------------------
int main() {

    int n = 5; // number of movies

    // Create a vector to store movie data
    vector<Movie> movies;

    // Adding movie records manually
    movies.push_back(Movie("DDLJ", 9.8, 1990, 170));
    movies.push_back(Movie("YJHD", 9.7, 2010, 150));
    movies.push_back(Movie("Sholay", 9.9, 1976, 180));
    movies.push_back(Movie("Avengers", 9.4, 1978, 200));
    movies.push_back(Movie("Singham", 9.2, 1979, 180));

    // Choice to decide sorting criteria
    // 1 ? Rating, 2 ? Year, 3 ? WatchTime
    int choice = 3; // Here, sorting is done by watch time

    // Create QuickSort object
    QuickSort sorter;

    // Call QuickSort function
    sorter.quickSort(movies, 0, n - 1, choice);

    // Display sorted movie list
    cout << "\nSorted Movies:\n";
    for (int i = 0; i < movies.size(); i++) {
        cout << movies[i].title
             << " | Rating: " << movies[i].imdbRating
             << " | Year: " << movies[i].releaseYear
             << " | WatchTime: " << movies[i].watchTime << endl;
    }

    return 0;
}

