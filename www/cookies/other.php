<?php
    // Set a cookie named "user" with value "JohnDoe" that expires in 1 hour
    setcookie("user", "JohnDoe", time() + 3600, "/"); // "/" means cookie is available across the whole domain

    echo "Cookie 'user' is set!";
?>