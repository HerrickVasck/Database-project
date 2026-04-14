USE LibraryManagementDB;

INSERT INTO roles (role_name) VALUES
('admin'),
('librarian'),
('member');

INSERT INTO users (full_name, address, phone, email, username, password, role_id, account_status) VALUES
('Herrick Vasck', '123 Main St', '6151112222', 'herrick@email.com', 'herrick', 'pass123', 3, 'active'),
('Tyrese Bailey', '456 Oak St', '6153334444', 'tyrese@email.com', 'tyrese', 'pass123', 2, 'active'),
('Admin User', '789 Pine St', '6155556666', 'admin@email.com', 'admin', 'admin123', 1, 'active');

INSERT INTO authors (author_name) VALUES
('George Orwell'),
('J.K. Rowling'),
('Harper Lee');

INSERT INTO categories (category_name) VALUES
('Fiction'),
('Fantasy'),
('Classic');

INSERT INTO books (title, author_id, publisher, isbn, category_id, publish_year) VALUES
('1984', 1, 'Secker & Warburg', '9780451524935', 1, 1949),
('Harry Potter and the Sorcerer''s Stone', 2, 'Bloomsbury', '9780439708180', 2, 1997),
('To Kill a Mockingbird', 3, 'J.B. Lippincott & Co.', '9780061120084', 3, 1960);

INSERT INTO book_copies (book_id, shelf_location, availability_status) VALUES
(1, 'A1', 'available'),
(1, 'A2', 'borrowed'),
(2, 'B1', 'available'),
(3, 'C1', 'available');
