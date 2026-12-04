PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS users (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	name TEXT NOT NULL,
	username TEXT NOT NULL UNIQUE,
	user_type TEXT NOT NULL CHECK (user_type IN ('Customer', 'KitchenStaff', 'Cashier', 'Manager', 'SysAdmin')),
	loyalty_points_id INTEGER UNIQUE,
	email TEXT,
	home_address TEXT,
	loyalty_points_balance INTEGER NOT NULL DEFAULT 0,
	credit_balance REAL NOT NULL DEFAULT 0.0,
	staff_id INTEGER UNIQUE
);

CREATE TABLE IF NOT EXISTS menu_items (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	name TEXT NOT NULL UNIQUE,
	category TEXT NOT NULL CHECK (category IN ('Sandwich', 'HotBeverage', 'ColdBeverage')),
	price REAL NOT NULL CHECK (price > 0.0)
);

CREATE TABLE IF NOT EXISTS ingredients (
	name TEXT PRIMARY KEY,
	quantity INTEGER NOT NULL DEFAULT 0
);

CREATE TABLE IF NOT EXISTS menu_items_ingredients (
	menu_items_id INTEGER NOT NULL,
	ingredient_name TEXT NOT NULL,
	quantity INTEGER NOT NULL CHECK (quantity > 0),
	PRIMARY KEY (menu_items_id, ingredient_name),
	FOREIGN KEY (menu_items_id) REFERENCES menu_items(id) ON DELETE CASCADE,
	FOREIGN KEY (ingredient_name) REFERENCES ingredients(name)
);

CREATE TABLE IF NOT EXISTS orders (
	order_id INTEGER PRIMARY KEY AUTOINCREMENT,
	customer_id INTEGER NOT NULL,
	order_type TEXT NOT NULL CHECK (order_type IN ('Online', 'InPerson')),
	status TEXT NOT NULL CHECK (status IN ('InProgress', 'Completed', 'PickedUp','Cancelled')),
	loyalty_points_used INTEGER NOT NULL DEFAULT 0,
	credit_used REAL NOT NULL DEFAULT 0.0,
	credit_returned REAL NOT NULL DEFAULT 0.0,
	created_at TEXT NOT NULL,
	completed_at TEXT,
	picked_up_at TEXT,
	cancelled_at TEXT,
	FOREIGN KEY (customer_id) REFERENCES users(id)
);

CREATE TABLE IF NOT EXISTS order_items (
	id INTEGER PRIMARY KEY AUTOINCREMENT,
	order_id INTEGER NOT NULL,
	menu_items_id INTEGER NOT NULL,
	unit_price_charged REAL NOT NULL,
	FOREIGN KEY (order_id) REFERENCES orders(order_id) ON DELETE CASCADE,
	FOREIGN KEY (menu_items_id) REFERENCES menu_items(id)
);
