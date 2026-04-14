USE LibraryManagementDB;

-- Search by title
SELECT b.title, a.author_name, c.category_name, b.isbn
FROM books b
JOIN authors a ON b.author_id = a.author_id
LEFT JOIN categories c ON b.category_id = c.category_id
WHERE b.title LIKE '%1984%';

-- Search by author
SELECT b.title, a.author_name, b.isbn
FROM books b
JOIN authors a ON b.author_id = a.author_id
WHERE a.author_name LIKE '%Orwell%';

-- Search by genre
SELECT b.title, a.author_name, c.category_name
FROM books b
JOIN authors a ON b.author_id = a.author_id
JOIN categories c ON b.category_id = c.category_id
WHERE c.category_name LIKE '%Fantasy%';

-- Search by ISBN
SELECT b.title, a.author_name, b.publisher, b.isbn
FROM books b
JOIN authors a ON b.author_id = a.author_id
WHERE b.isbn = '9780439708180';

-- Show available copies
SELECT b.title, bc.copy_id, bc.shelf_location, bc.availability_status
FROM books b
JOIN book_copies bc ON b.book_id = bc.book_id
WHERE bc.availability_status = 'available';
