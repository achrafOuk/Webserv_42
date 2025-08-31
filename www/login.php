<?php
// Simple login logic (for testing only — not secure for real use)
$valid_username = "admin";
$valid_password = "1234";
var_dump($_POST);
// Get posted data
$username = $_POST['username'] ?? '';
$password = $_POST['password'] ?? '';

// Validate credentials
if ($username === $valid_username && $password === $valid_password) {
    echo "<h2>Login successful</h2>";
} else {
    echo "<h2>Invalid username or password</h2>";
}
?>
