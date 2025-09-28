<?php
$upload_dir = 'uploads/';

// Ensure the uploads directory exists
if (!is_dir($upload_dir)) {
    mkdir($upload_dir, 0755, true);
}

var_dump($_FILES);
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    var_dump($_FILES);
    if (isset($_FILES['image']) && $_FILES['image']['error'] === UPLOAD_ERR_OK) {
        $file_tmp = $_FILES['image']['tmp_name'];
        $file_name = basename($_FILES['image']['name']);
        $file_type = mime_content_type($file_tmp);

        // Allow only image MIME types
        if (strpos($file_type, 'image/') === 0) {
            $destination = $upload_dir . $file_name;
            if (move_uploaded_file($file_tmp, $destination)) {
                echo "<h3>Upload successful!</h3>";
                echo "<p>Saved as: <strong>$destination</strong></p>";
                echo "<img src='$destination' style='max-width:300px;'>";
            } else {
                echo "<p style='color:red;'>Failed to move uploaded file.</p>";
            }
        } else {
            echo "<p style='color:red;'>File is not an image.</p>";
        }
    } else {
        echo "<p style='color:red;'>No file uploaded or error occurred.</p>";
    }
} else {
    echo "<p>Invalid request method.</p>";
}
?>
