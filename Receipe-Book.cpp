
#include <iostream>
#include <string>

using namespace std;

const int MAX_USERS = 10;
string usersUsername[MAX_USERS];
string usersPassword[MAX_USERS];
int numUsers = 0;

bool loggedIn = false;

void registerUser() {
    string username, password;
    cout << "Enter a username: ";
    cin >> username;
    cout << "Enter a password: ";
    cin >> password;
    for (int i = 0; i < numUsers; i++) {
        if (usersUsername[i] == username) {
            cout << "Username already exists!" << endl;
            return;
        }
    }
    if (numUsers < MAX_USERS) {
        usersUsername[numUsers] = username;
        usersPassword[numUsers] = password;
        numUsers++;
        cout << "User registered successfully!" << endl;
        loggedIn = true;
    } else {
        cout << "User limit reached!" << endl;
    }
}

void loginUser() {
    string username, password;
    cout << "Enter your username: ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;
    for (int i = 0; i < numUsers; i++) {
        if (usersUsername[i] == username && usersPassword[i] == password) {
            cout << "Login successful!" << endl;
            loggedIn = true;
            return;
        }
    }
    cout << "Invalid username or password!" << endl;
}

const int MAX_RECIPES = 100;

struct Recipe {
    string name;
    string ingredients;
    string instructions;
    string category;
};

Recipe recipes[MAX_RECIPES];
int recipeCount = 0;

void addInbuiltRecipe(const string& name, const string& ingredients, const string& instructions, const string& category) {
    if (recipeCount < MAX_RECIPES) {
        recipes[recipeCount].name = name;
        recipes[recipeCount].ingredients = ingredients;
        recipes[recipeCount].instructions = instructions;
        recipes[recipeCount].category = category;
        recipeCount++;
    }
}

void addRecipe() {
    if (recipeCount >= MAX_RECIPES) {
        cout << "Recipe book is full. Cannot add more recipes.\n";
        return;
    }
    cout << "Enter recipe name: ";
    cin.ignore();
    getline(cin, recipes[recipeCount].name);
    cout << "Enter ingredients: ";
    getline(cin, recipes[recipeCount].ingredients);
    cout << "Enter instructions: ";
    getline(cin, recipes[recipeCount].instructions);
    cout << "Enter category (breakfast/lunch/dinner): ";
    getline(cin, recipes[recipeCount].category);
    recipeCount++;
    cout << "Recipe added successfully.\n";
}

void editRecipe() {
    string name;
    cout << "Enter the name of the recipe to edit: ";
    cin.ignore();
    getline(cin, name);

    for (int i = 0; i < recipeCount; ++i) {
        if (recipes[i].name == name) {
            cout << "Editing " << name << ":\n";
            cout << "Enter new ingredients: ";
            getline(cin, recipes[i].ingredients);
            cout << "Enter new instructions: ";
            getline(cin, recipes[i].instructions);
            cout << "Enter new category: ";
            getline(cin, recipes[i].category);
            cout << "Recipe updated successfully.\n";
            return;
        }
    }
    cout << "Recipe not found.\n";
}

void deleteRecipe() {
    string name;
    cout << "Enter the name of the recipe to delete: ";
    cin.ignore();
    getline(cin, name);

    for (int i = 0; i < recipeCount; ++i) {
        if (recipes[i].name == name) {
            for (int j = i; j < recipeCount - 1; ++j) {
                recipes[j] = recipes[j + 1];
            }
            recipeCount--;
            cout << "Recipe deleted successfully.\n";
            return;
        }
    }
    cout << "Recipe not found.\n";
}

void viewRecipesByCategory(const string& category) {
    bool found = false;
    for (int i = 0; i < recipeCount; ++i) {
        if (recipes[i].category == category) {
            cout << "Recipe " << (i + 1) << ":\n";
            cout << "Name: " << recipes[i].name << "\n";
            cout << "Ingredients: " << recipes[i].ingredients << "\n";
            cout << "Instructions: " << recipes[i].instructions << "\n\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No " << category << " recipes available.\n";
    }
}

void viewRecipes() {
    if (recipeCount == 0) {
        cout << "No recipes available.\n";
        return;
    }
    cout << "Breakfast Recipes:\n";
    viewRecipesByCategory("breakfast");
    cout << "Lunch Recipes:\n";
    viewRecipesByCategory("lunch");
    cout << "Dinner Recipes:\n";
    viewRecipesByCategory("dinner");
}

void searchRecipe() {
    string name;
    cout << "Enter the name of the recipe to search: ";
    cin.ignore();
    getline(cin, name);

    for (int i = 0; i < recipeCount; ++i) {
        if (recipes[i].name == name) {
            cout << "Recipe found:\n";
            cout << "Name: " << recipes[i].name << "\n";
            cout << "Ingredients: " << recipes[i].ingredients << "\n";
            cout << "Instructions: " << recipes[i].instructions << "\n";
            cout << "Category: " << recipes[i].category << "\n";
            return;
        }
    }
    cout << "Recipe not found.\n";
}

void recipeManagementSystem() {
    addInbuiltRecipe("Pancakes", "Flour, Milk, Eggs, Sugar, Baking Powder", "Mix ingredients and cook on a skillet.", "breakfast");
    addInbuiltRecipe("Omelette", "Eggs, Salt, Pepper, Vegetables", "Whisk eggs and cook with vegetables in a pan.", "breakfast");
    addInbuiltRecipe("Spaghetti Bolognese", "Spaghetti, Ground Beef, Tomato Sauce, Onions, Garlic", "Cook spaghetti, prepare sauce, mix together.", "lunch");
    addInbuiltRecipe("Grilled Cheese Sandwich", "Bread, Cheese, Butter", "Butter bread, add cheese, and grill.", "lunch");
    addInbuiltRecipe("Caesar Salad", "Romaine Lettuce, Croutons, Caesar Dressing, Parmesan Cheese", "Toss all ingredients together.", "dinner");
    addInbuiltRecipe("Steak", "Steak, Salt, Pepper, Olive Oil", "Season steak and cook in a hot pan.", "dinner");

    int choice;
    while (true) {
        cout << "1. Add Recipe\n";
        cout << "2. Edit Recipe\n";
        cout << "3. Delete Recipe\n";
        cout << "4. View Recipes\n";
        cout << "5. Search Recipe\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addRecipe();
                break;
            case 2:
                editRecipe();
                break;
            case 3:
                deleteRecipe();
                break;
            case 4:
                viewRecipes();
                break;
            case 5:
                searchRecipe();
                break;
            case 6:
                cout << "Exiting...\n";
                return;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
}

int main() {
    int choice;
    while (true) {
        cout << "Login/Registration System" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                registerUser();
                if (loggedIn) {
                    recipeManagementSystem();
                }
                break;
            case 2:
                loginUser();
                if (loggedIn) {
                    recipeManagementSystem();
                }
                break;
            case 3:
                return 0;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
}

