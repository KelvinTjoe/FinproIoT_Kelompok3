const express = require('express');
const router = express.Router();
const cartController = require('../controllers/cart.controller');

router.get('/', cartController.getAllInCarts);
router.get('/addCart', cartController.addCart);
router.delete('/emptyCart', cartController.emptyCart);



module.exports = router;