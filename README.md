# Database-project
## Features
- User login system
- Search books by:
  - Title
  - Author
  - Genre
  - ISBN
- View available book copies
- Borrow books
- Return books
- View current loans
- Add new books (admin feature)

## Tech Stack
- Frontend: HTML, CSS, JavaScript
- Backend: C++
- Database: MySQL
- Server: C++ HTTP server

## Project Structure

LibraryManagementProject/
│── frontend/
│── backend/
│── database/
│── start_backend.sh
│── start_frontend.sh
│── start_all.sh


## Setup Instructions (Ubuntu)

### Install dependencies

sudo apt update
sudo apt install g++ mysql-server python3 libmysqlclient-dev -y


### Start MySQL

sudo systemctl start mysql


### Load database

mysql -u root -p
SOURCE database/create_tables.sql;
SOURCE database/insert_data.sql;


### Compile backend

cd backend
g++ -std=c++17 web_server.cpp -o web_server -lmysqlclient -pthread


### Run backend

./web_server


### Run frontend

cd ../frontend
python3 -m http.server 8000


### Open app

http://localhost:8000


## Demo Accounts
- Member: herrick / pass123
- Librarian: tyrese / pass123
- Admin: admin / admin123

## Demo Flow
1. Login
2. Search books
3. View available copies
4. Borrow a book
5. View loans
6. Return book
7. Add a new book

## Notes
- Backend communicates with frontend using HTTP requests
- Database updates in real time
- Developed on Ubuntu Linux

## Authors
- Herrick Vasck
- Tyrese Bailey
