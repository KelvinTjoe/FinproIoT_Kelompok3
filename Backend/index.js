const express = require('express');
require('dotenv').config();
// const cors = require('cors');

const app = express();
const port = process.env.PORT || 3000;

// const corsOptions = {
//     origin: ["localhost", "vercel.com"],
//     methods: ["GET", "POST", "PUT", "DELETE"],
// };

app.use(express.json());
// app.use(cors(corsOptions));

app.use('/items', require('./src/routes/item.route'));
// app.use('/recipe', require('./src/routes/recipe.route'));
// app.use('/review', require('./src/routes/review.route'));


app.listen(port, () => {
    console.log(`Server is running on port ${port}`);
});

// module.exports = app;