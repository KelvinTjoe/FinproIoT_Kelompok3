const express = require('express');
const router = express.Router();
const cartController = require('../controllers/cart.controller');

router.get('/', cartController.getAllInCart);
router.get('/addCart/:id', cartController.addItemToCart);
router.get('/pay', cartController.payAllCartItems);
router.get('/emptyCart', cartController.emptyCart);

module.exports = router;