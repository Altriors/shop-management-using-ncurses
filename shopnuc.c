#include <ncurses.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_CART_ITEMS 20

// Structure definitions
typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} Product;

typedef struct {
    Product* product;
    int quantity;
} CartItem;

// Global variables
Product inventory[MAX_PRODUCTS];
int product_count = 0;
CartItem cart[MAX_CART_ITEMS];
int cart_count = 0;

// Function prototypes
void init_ncurses();
void show_main_menu();
void shopkeeper_portal();
void customer_portal();
void add_product();
void view_inventory();
void modify_product();
void browse_products();
void add_to_cart();
void view_cart();
void checkout();
void display_message(const char* message);
void get_string_input(char* buffer, int max_length, int y, int x);
double get_double_input(int y, int x);
int get_int_input(int y, int x);

int main() {
    init_ncurses();
    show_main_menu();
    endwin();
    return 0;
}

void init_ncurses() {
    initscr();
    start_color();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    
    // Color pairs
    init_pair(1, COLOR_WHITE, COLOR_BLUE);   // Headers
    init_pair(2, COLOR_GREEN, COLOR_BLACK);  // Success messages
    init_pair(3, COLOR_RED, COLOR_BLACK);    // Error messages
}

void show_main_menu() {
    int choice;
    while (1) {
        clear();
        attron(COLOR_PAIR(1));
        mvprintw(0, 0, "SUPERMARKET MANAGEMENT SYSTEM");
        attroff(COLOR_PAIR(1));
        
        mvprintw(2, 0, "1. Shopkeeper Portal");
        mvprintw(3, 0, "2. Customer Portal");
        mvprintw(4, 0, "3. Exit");
        mvprintw(6, 0, "Enter your choice: ");
        
        refresh();
        
        choice = getch() - '0';
        
        switch(choice) {
            case 1:
                shopkeeper_portal();
                break;
            case 2:
                customer_portal();
                break;
            case 3:
                return;
        }
    }
}

void shopkeeper_portal() {
    int choice;
    while (1) {
        clear();
        attron(COLOR_PAIR(1));
        mvprintw(0, 0, "SHOPKEEPER PORTAL");
        attroff(COLOR_PAIR(1));
        
        mvprintw(2, 0, "1. Add Product");
        mvprintw(3, 0, "2. View Inventory");
        mvprintw(4, 0, "3. Modify Product");
        mvprintw(5, 0, "4. Return to Main Menu");
        mvprintw(7, 0, "Enter your choice: ");
        
        refresh();
        
        choice = getch() - '0';
        
        switch(choice) {
            case 1:
                add_product();
                break;
            case 2:
                view_inventory();
                break;
            case 3:
                modify_product();
                break;
            case 4:
                return;
        }
    }
}

void customer_portal() {
    int choice;
    while (1) {
        clear();
        attron(COLOR_PAIR(1));
        mvprintw(0, 0, "CUSTOMER PORTAL");
        attroff(COLOR_PAIR(1));
        
        mvprintw(2, 0, "1. Browse Products");
        mvprintw(3, 0, "2. Add to Cart");
        mvprintw(4, 0, "3. View Cart");
        mvprintw(5, 0, "4. Checkout");
        mvprintw(6, 0, "5. Return to Main Menu");
        mvprintw(8, 0, "Enter your choice: ");
        
        refresh();
        
        choice = getch() - '0';
        
        switch(choice) {
            case 1:
                browse_products();
                break;
            case 2:
                add_to_cart();
                break;
            case 3:
                view_cart();
                break;
            case 4:
                checkout();
                break;
            case 5:
                return;
        }
    }
}

void add_product() {
    clear();
    attron(COLOR_PAIR(1));
    mvprintw(0, 0, "ADD PRODUCT");
    attroff(COLOR_PAIR(1));
    
    if (product_count >= MAX_PRODUCTS) {
        display_message("Inventory is full!");
        return;
    }
    
    Product new_product;
    
    mvprintw(2, 0, "Enter product name: ");
    get_string_input(new_product.name, MAX_NAME_LENGTH, 2, 20);
    
    mvprintw(3, 0, "Enter price: $");
    new_product.price = get_double_input(3, 14);
    
    mvprintw(4, 0, "Enter quantity: ");
    new_product.quantity = get_int_input(4, 16);
    
    if (new_product.price <= 0 || new_product.quantity < 0) {
        display_message("Invalid price or quantity!");
        return;
    }
    
    inventory[product_count++] = new_product;
    display_message("Product added successfully!");
}

void view_inventory() {
    clear();
    attron(COLOR_PAIR(1));
    mvprintw(0, 0, "INVENTORY");
    attroff(COLOR_PAIR(1));
    
    if (product_count == 0) {
        display_message("No products in inventory!");
        return;
    }
    
    mvprintw(2, 0, "%-30s %-10s %-10s", "Product Name", "Price ($)", "Quantity");
    mvprintw(3, 0, "------------------------------------------------");
    
    for (int i = 0; i < product_count; i++) {
        mvprintw(i + 4, 0, "%-30s %-10.2f %-10d",
                inventory[i].name,
                inventory[i].price,
                inventory[i].quantity);
    }
    
    mvprintw(product_count + 5, 0, "Press any key to continue...");
    refresh();
    getch();
}

void modify_product() {
    clear();
    attron(COLOR_PAIR(1));
    mvprintw(0, 0, "MODIFY PRODUCT");
    attroff(COLOR_PAIR(1));
    
    if (product_count == 0) {
        display_message("No products in inventory!");
        return;
    }
    
    view_inventory();
    
    mvprintw(product_count + 6, 0, "Enter product number to modify (1-%d): ", product_count);
    int choice = get_int_input(product_count + 6, 40) - 1;
    
    if (choice < 0 || choice >= product_count) {
        display_message("Invalid product number!");
        return;
    }
    
    mvprintw(product_count + 7, 0, "New price (current: $%.2f): ", inventory[choice].price);
    double new_price = get_double_input(product_count + 7, 35);
    
    mvprintw(product_count + 8, 0, "New quantity (current: %d): ", inventory[choice].quantity);
    int new_quantity = get_int_input(product_count + 8, 35);
    
    if (new_price <= 0 || new_quantity < 0) {
        display_message("Invalid price or quantity!");
        return;
    }
    
    inventory[choice].price = new_price;
    inventory[choice].quantity = new_quantity;
    
    display_message("Product modified successfully!");
}

void browse_products() {
    clear();
    attron(COLOR_PAIR(1));
    mvprintw(0, 0, "AVAILABLE PRODUCTS");
    attroff(COLOR_PAIR(1));
    
    if (product_count == 0) {
        display_message("No products available!");
        return;
    }
    
    mvprintw(2, 0, "%-30s %-10s %-10s", "Product Name", "Price ($)", "Available");
    mvprintw(3, 0, "------------------------------------------------");
    
    for (int i = 0; i < product_count; i++) {
        mvprintw(i + 4, 0, "%-30s %-10.2f %-10d",
                inventory[i].name,
                inventory[i].price,
                inventory[i].quantity);
    }
    
    mvprintw(product_count + 5, 0, "Press any key to continue...");
    refresh();
    getch();
}

void add_to_cart() {
    clear();
    attron(COLOR_PAIR(1));
    mvprintw(0, 0, "ADD TO CART");
    attroff(COLOR_PAIR(1));
    
    if (product_count == 0) {
        display_message("No products available!");
        return;
    }
    
    if (cart_count >= MAX_CART_ITEMS) {
        display_message("Cart is full!");
        return;
    }
    
    browse_products();
    
    mvprintw(product_count + 6, 0, "Enter product number to add (1-%d): ", product_count);
    int choice = get_int_input(product_count + 6, 40) - 1;
    
    if (choice < 0 || choice >= product_count) {
        display_message("Invalid product number!");
        return;
    }
    
    mvprintw(product_count + 7, 0, "Enter quantity (max %d): ", inventory[choice].quantity);
    int quantity = get_int_input(product_count + 7, 30);
    
    if (quantity <= 0 || quantity > inventory[choice].quantity) {
        display_message("Invalid quantity!");
        return;
    }
    
    // Check if product is already in cart
    for (int i = 0; i < cart_count; i++) {
        if (cart[i].product == &inventory[choice]) {
            cart[i].quantity += quantity;
            inventory[choice].quantity -= quantity;
            display_message("Cart updated successfully!");
            return;
        }
    }
    
    // Add new item to cart
    cart[cart_count].product = &inventory[choice];
    cart[cart_count].quantity = quantity;
    cart_count++;
    
    inventory[choice].quantity -= quantity;
    display_message("Item added to cart successfully!");
}

void view_cart() {
    clear();
    attron(COLOR_PAIR(1));
    mvprintw(0, 0, "SHOPPING CART");
    attroff(COLOR_PAIR(1));
    
    if (cart_count == 0) {
        display_message("Cart is empty!");
        return;
    }
    
    double total = 0;
    mvprintw(2, 0, "%-30s %-10s %-10s %-10s", "Product Name", "Price ($)", "Quantity", "Subtotal");
    mvprintw(3, 0, "-----------------------------------------------------------");
    
    for (int i = 0; i < cart_count; i++) {
        double subtotal = cart[i].product->price * cart[i].quantity;
        total += subtotal;
        
        mvprintw(i + 4, 0, "%-30s %-10.2f %-10d $%-10.2f",
                cart[i].product->name,
                cart[i].product->price,
                cart[i].quantity,
                subtotal);
    }
    
    mvprintw(cart_count + 5, 0, "-----------------------------------------------------------");
    mvprintw(cart_count + 6, 0, "Total: $%.2f", total);
    mvprintw(cart_count + 8, 0, "Press any key to continue...");
    refresh();
    getch();
}

void checkout() {
    if (cart_count == 0) {
        display_message("Cart is empty!");
        return;
    }
    
    clear();
    attron(COLOR_PAIR(1));
    mvprintw(0, 0, "CHECKOUT - FINAL RECEIPT");
    attroff(COLOR_PAIR(1));
    
    double total = 0;
    mvprintw(2, 0, "%-30s %-10s %-10s %-10s", "Product Name", "Price ($)", "Quantity", "Subtotal");
    mvprintw(3, 0, "-----------------------------------------------------------");
    
    for (int i = 0; i < cart_count; i++) {
        double subtotal = cart[i].product->price * cart[i].quantity;
        total += subtotal;
        
        mvprintw(i + 4, 0, "%-30s %-10.2f %-10d $%-10.2f",
                cart[i].product->name,
                cart[i].product->price,
                cart[i].quantity,
                subtotal);
    }
    
    mvprintw(cart_count + 5, 0, "-----------------------------------------------------------");
    mvprintw(cart_count + 6, 0, "Total Amount Due: $%.2f", total);
    
    // Clear cart after checkout
    cart_count = 0;
    
    mvprintw(cart_count + 8, 0, "Thank you for shopping with us!");
    mvprintw(cart_count + 9, 0, "Press any key to continue...");
    refresh();
    getch();
}

void display_message(const char* message) {
    clear();
    mvprintw(LINES/2, (COLS-strlen(message))/2, "%s", message);
    mvprintw(LINES/2 + 1, (COLS-23)/2, "Press any key to continue...");
    refresh();
    getch();
}

void get_string_input(char* buffer, int max_length, int y, int x) {
    echo();
    mvgetnstr(y, x, buffer, max_length - 1);
    noecho();
}

double get_double_input(int y, int x) {
    char buffer[20];
    echo();
    mvgetnstr(y, x, buffer, 19);
    noecho();
    return atof(buffer);
}

int get_int_input(int y, int x) {
    char buffer[20];
    echo();
    mvgetnstr(y, x, buffer, 19);
    noecho();
    return atoi(buffer);
}