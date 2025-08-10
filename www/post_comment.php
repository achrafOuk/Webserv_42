<?php
// Check if form data was sent
if ($_SERVER["REQUEST_METHOD"] == "POST") {
    // Collect form data
    $username = htmlspecialchars($_POST['username']);
    $comment = htmlspecialchars($_POST['comment']);

    // For this example, let's just display the comment and username.
    // In a real-world scenario, you would typically save this to a database.

    echo "<h1>Comment Posted</h1>";
    echo "<p><strong>Name:</strong> " . $username . "</p>";
    echo "<p><strong>Comment:</strong> " . $comment . "</p>";
}
?>
