<?php
if ($_SERVER["REQUEST_METHOD"] == "POST") {
    var_dump($_POST);
    die(0);
    // Check if the file was uploaded without errors
    if (isset($_FILES['file']) && $_FILES['file']['error'] === UPLOAD_ERR_OK) {
        $username = htmlspecialchars($_POST['username']);
        $fileTmpPath = $_FILES['file']['tmp_name'];
        $fileName = $_FILES['file']['name'];
        $fileSize = $_FILES['file']['size'];
        $fileType = $_FILES['file']['type'];
        
        // Define the directory to store the uploaded image
        $uploadDir = 'uploads/';

        // Make sure the upload directory exists
        if (!is_dir($uploadDir)) {
            mkdir($uploadDir, 0777, true); // Create the directory if it doesn't exist
        }

        // Define the path to store the uploaded file
        $uploadFilePath = $uploadDir . basename($fileName);

        // Move the file from temp location to the desired folder
        if (move_uploaded_file($fileTmpPath, $uploadFilePath)) {
            echo "<h1>File uploaded successfully!</h1>";
            echo "<p><strong>Username:</strong> $username</p>";
            echo "<p><strong>File:</strong> $fileName</p>";
            echo "<p><strong>File Size:</strong> $fileSize bytes</p>";
            echo "<p><strong>File Type:</strong> $fileType</p>";
            echo "<p><strong>Uploaded Image:</strong></p>";
            echo "<img src='$uploadFilePath' alt='$fileName' width='300'>";
        } else {
            echo "<p>There was an error uploading your file.</p>";
        }
    } else {
        echo "<p>No file uploaded or an error occurred during the upload.</p>";
    }
}
?>
