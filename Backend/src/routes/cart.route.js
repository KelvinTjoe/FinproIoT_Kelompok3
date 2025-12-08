const express = require('express');
const router = express.Router();
const cartController = require('../controllers/cart.controller');

// router.get('/', cartController.getAllInCarts);
router.get('/addCart/:id', cartController.addItemToCart);
router.get('/emptyCart', cartController.emptyCart);



module.exports = router;