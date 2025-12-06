const express = require('express');
const router = express.Router();
const itemController = require('../controllers/item.controller');

router.get('/', itemController.getAllItems);
router.get('/:id', itemController.getItemById);
router.put('/update', itemController.updateQuantity);

module.exports = router;