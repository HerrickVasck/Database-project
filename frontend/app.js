const API_BASE = "http://localhost:8080";

function saveUser(user) {
  localStorage.setItem("libraryUser", JSON.stringify(user));
}

function getUser() {
  const raw = localStorage.getItem("libraryUser");
  return raw ? JSON.parse(raw) : null;
}

function logout() {
  localStorage.removeItem("libraryUser");
  alert("Logged out");
  window.location.href = "index.html";
}

function renderLoginStatus() {
  const box = document.getElementById("loginStatus");
  if (!box) return;

  const user = getUser();
  if (user) {
    box.innerHTML = `
      <p><strong>Logged in as:</strong> ${user.full_name} (Role ID: ${user.role_id})</p>
      <button onclick="logout()">Logout</button>
    `;
  } else {
    box.innerHTML = `<p>Not logged in</p>`;
  }
}

async function loginUser() {
  const username = document.getElementById("username").value.trim();
  const password = document.getElementById("password").value.trim();

  if (!username || !password) {
    alert("Enter username and password");
    return;
  }

  const url = `${API_BASE}/api/login?username=${encodeURIComponent(username)}&password=${encodeURIComponent(password)}`;
  const res = await fetch(url);
  const data = await res.json();

  if (data.success) {
    saveUser(data);
    alert("Login successful");
    window.location.href = "search.html";
  } else {
    alert(data.message || "Login failed");
  }
}

async function searchBooks() {
  const type = document.getElementById("searchType").value;
  const q = document.getElementById("searchInput").value.trim();

  if (!q) {
    alert("Enter a search value");
    return;
  }

  const url = `${API_BASE}/api/search?type=${encodeURIComponent(type)}&q=${encodeURIComponent(q)}`;
  const res = await fetch(url);
  const data = await res.json();

  const output = document.getElementById("results");
  output.innerHTML = "";

  if (!data.success || !data.results.length) {
    output.innerHTML = "<p>No results found.</p>";
    return;
  }

  let html = `
    <table>
      <tr>
        <th>Book ID</th>
        <th>Title</th>
        <th>Author</th>
        <th>Genre</th>
        <th>ISBN</th>
      </tr>
  `;

  data.results.forEach(book => {
    html += `
      <tr>
        <td>${book.book_id}</td>
        <td>${book.title}</td>
        <td>${book.author_name}</td>
        <td>${book.category_name}</td>
        <td>${book.isbn}</td>
      </tr>
    `;
  });

  html += "</table>";
  output.innerHTML = html;
}

async function loadAvailableBooks() {
  const res = await fetch(`${API_BASE}/api/available`);
  const data = await res.json();

  const output = document.getElementById("availableResults");
  if (!output) return;

  output.innerHTML = "";

  if (!data.success || !data.results.length) {
    output.innerHTML = "<p>No available books.</p>";
    return;
  }

  let html = `
    <table>
      <tr>
        <th>Copy ID</th>
        <th>Title</th>
        <th>Author</th>
        <th>Shelf</th>
        <th>Status</th>
        <th>Action</th>
      </tr>
  `;

  data.results.forEach(book => {
    html += `
      <tr>
        <td>${book.copy_id}</td>
        <td>${book.title}</td>
        <td>${book.author_name}</td>
        <td>${book.shelf_location}</td>
        <td>${book.availability_status}</td>
        <td><button onclick="borrowBook('${book.copy_id}')">Borrow</button></td>
      </tr>
    `;
  });

  html += "</table>";
  output.innerHTML = html;
}

async function borrowBook(copyId) {
  const user = getUser();
  if (!user) {
    alert("Please log in first");
    return;
  }

  const res = await fetch(`${API_BASE}/api/borrow?user_id=${encodeURIComponent(user.user_id)}&copy_id=${encodeURIComponent(copyId)}`);
  const data = await res.json();

  alert(data.message || "Done");
  loadAvailableBooks();
  loadMyLoans();
}

async function loadMyLoans() {
  const user = getUser();
  const output = document.getElementById("loanResults");
  if (!output) return;

  if (!user) {
    output.innerHTML = "<p>Please log in first.</p>";
    return;
  }

  const res = await fetch(`${API_BASE}/api/myloans?user_id=${encodeURIComponent(user.user_id)}`);
  const data = await res.json();

  output.innerHTML = "";

  if (!data.success || !data.results.length) {
    output.innerHTML = "<p>No loans found.</p>";
    return;
  }

  let html = `
    <table>
      <tr>
        <th>Loan ID</th>
        <th>Title</th>
        <th>Issue Date</th>
        <th>Due Date</th>
        <th>Return Date</th>
      </tr>
  `;

  data.results.forEach(loan => {
    html += `
      <tr>
        <td>${loan.loan_id}</td>
        <td>${loan.title}</td>
        <td>${loan.issue_date}</td>
        <td>${loan.due_date}</td>
        <td>${loan.return_date || "Not returned"}</td>
      </tr>
    `;
  });

  html += "</table>";
  output.innerHTML = html;
}

async function returnBookById() {
  const loanId = document.getElementById("loanId").value.trim();
  if (!loanId) {
    alert("Enter a loan ID");
    return;
  }

  const res = await fetch(`${API_BASE}/api/return?loan_id=${encodeURIComponent(loanId)}`);
  const data = await res.json();

  alert(data.message || "Done");
  loadMyLoans();
  loadAvailableBooks();
}

async function addBook() {
  const title = document.getElementById("title").value.trim();
  const author = document.getElementById("author").value.trim();
  const publisher = document.getElementById("publisher").value.trim();
  const isbn = document.getElementById("isbn").value.trim();
  const genre = document.getElementById("genre").value.trim();
  const year = document.getElementById("year").value.trim();
  const shelf = document.getElementById("shelf").value.trim();

  if (!title || !author || !publisher || !isbn || !genre || !year || !shelf) {
    alert("Fill in all book fields");
    return;
  }

  const url = `${API_BASE}/api/addbook?title=${encodeURIComponent(title)}&author=${encodeURIComponent(author)}&publisher=${encodeURIComponent(publisher)}&isbn=${encodeURIComponent(isbn)}&genre=${encodeURIComponent(genre)}&year=${encodeURIComponent(year)}&shelf=${encodeURIComponent(shelf)}`;
  const res = await fetch(url);
  const data = await res.json();

  alert(data.message || "Done");
}

document.addEventListener("DOMContentLoaded", () => {
  renderLoginStatus();

  if (document.getElementById("availableResults")) {
    loadAvailableBooks();
  }

  if (document.getElementById("loanResults")) {
    loadMyLoans();
  }
});
