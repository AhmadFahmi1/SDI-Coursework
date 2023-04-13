const express = require('express');
const nodemailer = require('nodemailer');
const sqlite3 = require('sqlite3').verbose();
const crypto = require('crypto');

const app = express();
const port = 3000;

// Connect to the SQLite database
const db = new sqlite3.Database('/home/ntu-user/build-signuppage-Desktop-Debug/signup-db', (err) => {
  if (err) {
    return console.error(err.message);
  }
  console.log('Connected to the SQLite database.');
});

// Middleware
app.use(express.json());

app.post('/sendEmailVerification', (req, res) => {
  const email = req.body.email;
  const userId = req.body.userId;
  // Generate a new token
  const token = crypto.randomBytes(16).toString('hex');

  // Store the token in the database
  const sql = `UPDATE users SET token = ? WHERE id = ?`;
  db.run(sql, [token, userId], (err) => {
    if (err) {
      console.error(err.message);
      res.status(500).send('Failed to store token');
      return;
    }

    // Send the email with the verification link
    const transporter = nodemailer.createTransport({
      service: 'outlook',
      auth: {
        user: 'thedummysmtp@outlook.com',
        pass: '76874031Ab',
      },
    });

	const mailOptions = {
  from: 'thedummysmtp@outlook.com',
  to: email,
  subject: 'Email verification',
  text: `Please verify your email address by clicking the following link: http://localhost:3000/verifyEmail?token=${token}&userId=${userId}`,
  html: `<p>Please verify your email address by clicking the following link:</p>
         <a href="http://localhost:3000/verifyEmail?token=${token}&userId=${userId}">http://localhost:3000/verifyEmail?token=${token}&userId=${userId}</a>`,
};






    transporter.sendMail(mailOptions, (error, info) => {
      if (error) {
        console.log(error);
        res.status(500).send('Failed to send email verification');
      } else {
        console.log('Email verification sent: ' + info.response);
        res.status(200).send('Email verification sent');
      }
    });
  });
});

app.get('/verifyEmail', (req, res) => {
  const token = req.query.token;
  const userId = req.query.userId;

  // Verify the user by looking up the token in the database and setting the verified field to 1
  const sql = `UPDATE users SET verified = 1, token = NULL WHERE id = ? AND token = ?`;
  db.run(sql, [userId, token], (err) => {
    if (err) {
      console.error(err.message);
      res.status(500).send('Failed to verify user');
      return;
    }

    res.send('Your account has been successfully verified!');
  });
});

app.listen(port, () => {
  console.log(`Server listening on port ${port}`);
});

