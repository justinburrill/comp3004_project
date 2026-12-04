PRAGMA foreign_keys = ON;
BEGIN TRANSACTION;

INSERT INTO users (id, name, username, user_type, loyalty_points_id, email, home_address, loyalty_points_balance, credit_balance, staff_id) VALUES
(1, 'Jane Doe',  'JDeey',  'Customer',  1001, 'janedoe@fakemail.com',  '123 Sesame St',  10, 0.0, NULL),
(2, 'George Johnson',   'Georson',  'Customer',  1002,  'georgio@fakemail.com',  '223 Rock Ave',  8, 5.0, NULL),
(3, 'Bob Pa',   'Patroly',  'Customer',  1003,  'bensin023@fakemail.com',  '321 Biltmore Cres',  6, 0.0, NULL),
(4, 'Clent Clark',   'CCerk',  'Customer',  1004,  'sharkattack@fakmail.com',  '10 Seawater St',  9, 4.59, NULL),
(5, 'Brandon Bark',   'MR Bark',  'Customer',  1005,  'treesman@fakemail.com',  '192 Oak St',  5, 0.0, NULL),
(6, 'Greg Heffley',   'WhimpyGuy',  'KitchenStaff',  1006, NULL, NULL,0, 0.0, 201),
(7, 'Alex Rivera',   'ARiveraCash',  'KitchenStaff',  1007,  NULL, NULL, 0, 0.0, 202),
(8, 'Cindy Block',   'ACindyDC',  'Cashier',  1008,  NULL, NULL, 0, 0.0, 203),
(9, 'Cash Ear',   'LovesBurgers',  'Cashier',  1009,  NULL, NULL, 0, 0.0, 204),
(10, 'Man Ajor',   'ClintEastwood',  'Manager',  1010,  NULL, NULL, 0, 0.0, 205),
(11, 'Bill Bossa',   'Barbie',  'SysAdmin',  1011,  NULL, NULL, 0, 0.0, 206);

INSERT INTO ingredients (name, quantity) VALUES
    ('Bacon', 80),
    ('Lettuce', 100),
    ('Tomato', 100),
    ('Bread', 45),
    ('Bagel Bread', 45),
    ('Chicken', 60),
    ('Steak', 35),
    ('Pork', 29),
    ('Lemon', 25),
    ('Mayo', 60),
    ('Tea Leaves', 80),
    ('Tomato Sauce', 40),
    ('Cream Cheese', 92),
    ('Cheese', 57),
    ('Coffee Beans', 280),
    ('Chocolate', 45),
    ('Milk', 165),
    ('Sugar', 180),
    ('Ice', 368),
    ('Salt', 180);
    
INSERT INTO menu_items (id, name, category, price) VALUES
    (1,  'BLT Sandwich',         'Sandwich',     8.99),
    (2,  'Cream Cheese Bagel',   'Sandwich',     6.49),
    (3,  'Meat Lovers Sandwich', 'Sandwich',     9.99),
    (4,  'Coffee',               'HotBeverage',  3.99),
    (5,  'Tea',                  'HotBeverage',  3.99),
    (6,  'Hot Chocolate',        'HotBeverage',  4.49),
    (7,  'Large Coffee',         'HotBeverage',  6.49),
    (8,  'Iced Tea',             'ColdBeverage', 3.99),
    (9,  'Iced Coffee',          'ColdBeverage', 4.49),
    (10, 'Large Iced Coffee',    'ColdBeverage', 7.49);
    
    
    
INSERT INTO menu_items_ingredients (menu_items_id, ingredient_name, quantity) VALUES
    -- BLT Sandwich (1)
    (1, 'Bread', 1), (1, 'Bacon', 3), (1, 'Lettuce', 1), (1, 'Tomato', 1), (1, 'Mayo', 1),
    -- Cream Cheese Bagel (2)
    (2, 'Bagel Bread', 1), (2, 'Cream Cheese', 1),
    -- Meat Lovers Sandwich (3)
    (3, 'Bread', 1), (3, 'Bacon', 2), (3, 'Chicken', 2), (3, 'Pork', 2), (3, 'Steak', 1), (3, 'Tomato Sauce', 1), (3, 'Cheese', 1),
    -- Coffee (4)
    (4, 'Coffee Beans', 1), (4, 'Sugar', 2),
    -- Tea (5)
    (5, 'Tea Leaves', 2), (5, 'Sugar', 2),
    -- Hot Chocolate (6)
    (6, 'Sugar', 1), (6, 'Chocolate', 2), (6, 'Milk', 1),
    -- Large Coffee (7)
    (7, 'Coffee Beans', 2), (7, 'Sugar', 3),
    -- Iced Tea (8)
    (8, 'Sugar', 3), (8, 'Lemon', 1), (8, 'Tea Leaves', 1), (8, 'Ice', 3),
    -- Iced Coffee (9)
    (9, 'Sugar', 2), (9, 'Coffee Beans', 2), (9, 'Ice', 5),
    -- Large Iced Coffee (10)
    (10, 'Sugar', 3), (10, 'Coffee Beans', 4), (10, 'Ice', 8);
    
INSERT INTO orders (order_id, customer_id, order_type, status, loyalty_points_used, credit_used, credit_returned, created_at, completed_at, picked_up_at, cancelled_at) VALUES
    (1,  1, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-01:09:15', '2026-11-01:09:22', '2026-11-01:09:30', NULL), -- Meat Lovers (9.99 * 1.15 = 11.49 -> 3 pts)
    (2,  1, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-03:10:05', '2026-11-03:10:12', '2026-11-03:10:20', NULL), -- BLT (8.99 * 1.15 = 10.34 -> 3 pts)
    (3,  1, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-05:14:10', '2026-11-05:14:18', '2026-11-05:14:25', NULL), -- Large Iced Coffee (7.49 * 1.15 = 8.61 -> 2 pts)
    (4,  1, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-07:08:40', '2026-11-07:08:45', '2026-11-07:08:50', NULL), -- Hot Chocolate (4.49 * 1.15 = 5.16 -> 1 pt)
    (5,  1, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-09:11:00', '2026-11-09:11:05', '2026-11-09:11:12', NULL), -- Coffee (3.99 * 1.15 = 4.59 -> 1 pt)

-- Customer 2 (George Johnson): 4 PickedUp + 1 Cancelled (with $5.00 credit returned) -> 2+2+2+2 = 8 pts
    (6,  2, 'Online', 'PickedUp',  0, 0.0, 0.0, '2026-11-02:12:00', '2026-11-02:12:08', '2026-11-02:12:15', NULL), -- Large Coffee (6.49 * 1.15 = 7.46 -> 2 pts)
    (7,  2, 'Online', 'PickedUp',  0, 0.0, 0.0, '2026-11-04:13:20', '2026-11-04:13:27', '2026-11-04:13:35', NULL), -- Large Iced Coffee (7.49 * 1.15 = 8.61 -> 2 pts)
    (8,  2, 'Online', 'PickedUp',  0, 0.0, 0.0, '2026-11-06:09:50', '2026-11-06:09:58', '2026-11-06:10:05', NULL), -- Cream Cheese Bagel (6.49 * 1.15 = 7.46 -> 2 pts)
    (9,  2, 'Online', 'PickedUp',  0, 0.0, 0.0, '2026-11-08:15:10', '2026-11-08:15:16', '2026-11-08:15:22', NULL), -- Large Coffee (6.49 * 1.15 = 7.46 -> 2 pts)
    (10, 2, 'Online', 'Cancelled', 0, 0.0, 5.0, '2026-11-10:16:00', NULL,                NULL,                '2026-11-10:16:04'),

-- Customer 3 (Bob Pa): 5 PickedUp orders -> 3+1+1+1+0 = 6 pts
    (11, 3, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-01:12:30', '2026-11-01:12:40', '2026-11-01:12:48', NULL), -- BLT (8.99 * 1.15 = 10.34 -> 3 pts)
    (12, 3, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-03:08:15', '2026-11-03:08:20', '2026-11-03:08:25', NULL), -- Tea (3.99 * 1.15 = 4.59 -> 1 pt)
    (13, 3, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-05:11:45', '2026-11-05:11:50', '2026-11-05:11:55', NULL), -- Iced Tea (3.99 * 1.15 = 4.59 -> 1 pt)
    (14, 3, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-07:14:00', '2026-11-07:14:06', '2026-11-07:14:12', NULL), -- Iced Coffee (4.49 * 1.15 = 5.16 -> 1 pt)
    (15, 3, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-09:16:20', '2026-11-09:16:25', '2026-11-09:16:30', NULL), -- Coffee (3.99 * 1.15 = 4.59 -> 1 pt, or keep balance at 6 by using 1 pt here)

-- Customer 4 (Clent Clark): 4 PickedUp + 1 Cancelled (with $4.59 credit returned) -> 3+2+2+2 = 9 pts
    (16, 4, 'Online', 'PickedUp',  0, 0.0, 0.0,  '2026-11-02:10:00', '2026-11-02:10:10', '2026-11-02:10:18', NULL), -- Meat Lovers (9.99 * 1.15 = 11.49 -> 3 pts)
    (17, 4, 'Online', 'PickedUp',  0, 0.0, 0.0,  '2026-11-04:11:30', '2026-11-04:11:36', '2026-11-04:11:42', NULL), -- Cream Cheese Bagel (6.49 * 1.15 = 7.46 -> 2 pts)
    (18, 4, 'Online', 'PickedUp',  0, 0.0, 0.0,  '2026-11-06:13:15', '2026-11-06:13:22', '2026-11-06:13:30', NULL), -- Large Iced Coffee (7.49 * 1.15 = 8.61 -> 2 pts)
    (19, 4, 'Online', 'PickedUp',  0, 0.0, 0.0,  '2026-11-08:14:45', '2026-11-08:14:52', '2026-11-08:15:00', NULL), -- Large Coffee (6.49 * 1.15 = 7.46 -> 2 pts)
    (20, 4, 'Online', 'Cancelled', 0, 0.0, 4.59, '2026-11-10:09:05', NULL,                NULL,                '2026-11-10:09:10'),

-- Customer 5 (Brandon Bark): 5 PickedUp orders -> 1+1+1+1+1 = 5 pts
    (21, 5, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-01:08:00', '2026-11-01:08:05', '2026-11-01:08:10', NULL), -- Coffee (3.99 * 1.15 = 4.59 -> 1 pt)
    (22, 5, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-03:09:20', '2026-11-03:09:25', '2026-11-03:09:30', NULL), -- Tea (3.99 * 1.15 = 4.59 -> 1 pt)
    (23, 5, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-05:10:15', '2026-11-05:10:21', '2026-11-05:10:27', NULL), -- Iced Tea (3.99 * 1.15 = 4.59 -> 1 pt)
    (24, 5, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-07:12:40', '2026-11-07:12:46', '2026-11-07:12:52', NULL), -- Hot Chocolate (4.49 * 1.15 = 5.16 -> 1 pt)
    (25, 5, 'Online', 'PickedUp', 0, 0.0, 0.0, '2026-11-09:15:00', '2026-11-09:15:06', '2026-11-09:15:12', NULL); -- Iced Coffee (4.49 * 1.15 = 5.16 -> 1 pt)


INSERT INTO order_items (order_id, menu_items_id, unit_price_charged) VALUES
    (1,  3,  9.99),
    (2,  1,  8.99),
    (3,  10, 7.49),
    (4,  6,  4.49),
    (5,  4,  3.99),
    (6,  7,  6.49),
    (7,  10, 7.49),
    (8,  2,  6.49),
    (9,  7,  6.49),
    (10, 4,  3.99),
    (11, 1,  8.99),
    (12, 5,  3.99),
    (13, 8,  3.99),
    (14, 9,  4.49),
    (15, 4,  3.99),
    (16, 3,  9.99),
    (17, 2,  6.49),
    (18, 10, 7.49),
    (19, 7,  6.49),
    (20, 6,  4.49),
    (21, 4,  3.99),
    (22, 5,  3.99),
    (23, 8,  3.99),
    (24, 6,  4.49),
    (25, 9,  4.49);

COMMIT;
  
    

