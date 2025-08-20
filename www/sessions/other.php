<?php
// Start session to store login status (optional)
session_start();

// $user = $_SESSION['user'];
if (!isset($_SESSION['user']))
{
    header("Location: /sessions/login.php");
    die();
}
echo "welcome to dashboard " . $_SESSION['user'] . '<br\>';
?>