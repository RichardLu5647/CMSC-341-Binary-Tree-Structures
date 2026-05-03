#include "fleet.h"

// Name: Fleet
// Default constructor for the fleet class, initializes variables.
Fleet::Fleet(){
  m_root = nullptr;  // The first node of the fleet.
  m_type = NONE;  // The type of tree the fleet will be.
}

// Name: Fleet
// Overloaded constructor to initialize variables with given parameters.
Fleet::Fleet(TREETYPE type){
  m_root = nullptr;
  // Makes sure type is valid.
  if (type == BST || type == AVL || type == NONE || type == SPLAY){
    m_type = type;
  }
  else{
    m_type = NONE;
  }
}

// Name: ~Fleet
// Deconstructor for the fleet class, resets and deallocated the fleet.
Fleet::~Fleet(){
  // Calls clear to deallocate and reset.
  clear();
}

// Name: clear
// Resets and deallocates all variables in the tree class.
void Fleet::clear(){
  clear(m_root);
  m_type = NONE;
}

// Name: clears
// Helper recursion function to clear and deallocate variables.
void Fleet::clear(Ship *aShip){
  // Makes sure fleet is not empty.
  if (aShip != nullptr){
    // Deletes the left and right nodes if exists.
    clear(aShip->m_left);
    clear(aShip->m_right);
    delete aShip;
    aShip = nullptr;
  }
}

// Name: rotateR
// Does a right rotate on a parent.
void Fleet::rotateR(Ship *&aShip){
  // Makes sure aShip is valid.
  if (aShip != nullptr){
    Ship *z = aShip, *y = aShip->m_left;  // Ships used in rotation.
    // Performs a right rotate.
    z->m_left = y->m_right;
    y->m_right = z;
    // y becomes new parent.
    aShip = y;
    adjustHeight(aShip->m_right);
    adjustHeight(aShip);
  }
}

// Name: rotateL
// Does a left rotate on a parent.
void Fleet::rotateL(Ship *&aShip){
  // Makes sure aShip is valid.
  if (aShip != nullptr){
    Ship *z = aShip, *y = aShip->m_right;  // Ships used in rotation.
    // Performs a left rotate.
    z->m_right = y->m_left;
    y->m_left = z;
    // y becomes new parent.
    aShip = y;
    adjustHeight(aShip->m_left);
    adjustHeight(aShip);
  }
}


// Name: insert
// Inserts a ship into the fleet and then shifts the fleet based on the type of fleet.
void Fleet::insert(const Ship& ship){
  bool inserted = false;  // If insertion was successful.
  // Makes sure ship is valid and fleet type is not NONE.
  if (ship.m_id <= MAXID && ship.m_id >= MINID && m_type != NONE){
    insert(ship, m_root, inserted);
  }
}

// Name: insert
// Recursive helper function that inserts a ship if valid.
void Fleet::insert(Ship ship, Ship *&aShip, bool &inserted){
  // Inserts node and insertion was successful.
  if (aShip == nullptr){
    // Adds the ship and insertion was successful.
    aShip = new Ship(ship.m_id, ship.m_type, ship.m_state);
    inserted = true;
  }
  // If current ship is greater than inserted ship then move to left.
  else if (aShip->m_id > ship.m_id){
    insert(ship, aShip->m_left, inserted);
    // Adjusts the height only if insertion was successful
    if (inserted){
      adjustHeight(aShip);
      // If its an AVL then balance the node.
      if (m_type == AVL){
        partBalance(aShip);
      }
      else if(m_type == SPLAY){
        rotateR(aShip);
      }
    }
  }
  // If current ship is less than inserted ship then move to right.
  else if (aShip->m_id < ship.m_id){
    insert(ship, aShip->m_right, inserted);
    // Adjusts the height only if insertion was successful
    if (inserted){
      adjustHeight(aShip);
      // If its an AVL then balance the node.
      if (m_type == AVL){
        partBalance(aShip);
      }
      else if(m_type == SPLAY){
        rotateL(aShip);
      }
    }
  }
  // If current ship has same ID has inserted ship then nothing happens and ends loop.
}


// Name: partBalance
// Helper function that balances a parent node.
void Fleet::partBalance(Ship *&aShip){
  int maxDiff = 1;  // Maximum difference between children heights.
  int leftHt1 = -1, rightHt1 = -1;  // Heights of the children, -1 is height of nullptr.
  // Gets the height of the children if they exists, if not then height is -1.
  if (aShip->m_left){
    leftHt1 = aShip->m_left->m_height;
  }
  if (aShip->m_right){
    rightHt1 = aShip->m_right->m_height;
  }
  // Checks to see if the children are balanced.
  if (abs(leftHt1 - rightHt1) > maxDiff){
    int leftHt2 = -1, rightHt2 = -1;  // Heights of children of children.
    // If right child is greater than left child compare right's children.
    if (rightHt1 > leftHt1){
      // Gets the height of the children's children if they exists, if not then height is -1.
      if (aShip->m_right->m_left){
        leftHt2 = aShip->m_right->m_left->m_height;
      }
      if (aShip->m_right->m_right){
        rightHt2 = aShip->m_right->m_right->m_height;
      }
      // If right child's right child is greater, then left rotate on node.
      if (rightHt2 > leftHt2 || rightHt2 == leftHt2){
        rotateL(aShip);
      }
      // If right child's left child is greater, then right rotate on right child and left on node.
      else {
        rotateR(aShip->m_right);
        rotateL(aShip);
      }
    }
    // If left child is greater than right child compare right's children.
    else {
      // Gets the height of the children's children if they exists, if not then height is -1.
      if (aShip->m_left->m_left){
        leftHt2 = aShip->m_left->m_left->m_height;
      }
      if (aShip->m_left->m_right){
        rightHt2 = aShip->m_left->m_right->m_height;
      }
      // If left child's left child is greater, then right rotate on node.
      if (leftHt2 > rightHt2 || rightHt2 == leftHt2){
        rotateR(aShip);
      }
      // If left child's right child is greater, then left rotate on left child and right on node.
      else {
        rotateL(aShip->m_left);
        rotateR(aShip);
      }
    }
  }
}

// Name: adjustHeight
// Adjusts the height of the ships after any operation.
void Fleet::adjustHeight(Ship *&aShip){
  int difference = 1;  // The correct difference between parent and child height.
  // If left child exists while right child doesn't.
  if (aShip->m_left && !aShip->m_right){
    // If the parent height is exactly one greater than child height.
    if (aShip->m_left->m_height + difference != aShip->m_height){
      aShip->m_height = aShip->m_left->m_height + difference;
    }
  }
  // If right child exists while left child doesn't.
  else if(aShip->m_right && !aShip->m_left){
    // If the parent height is exactly one greater than child height.
    if (aShip->m_right->m_height + difference != aShip->m_height){
      aShip->m_height = aShip->m_right->m_height + difference;
    }
  }
  // If both children exists.
  else if(aShip->m_right && aShip->m_left){
    int maxHeight = 0;  // The child with tallest height will be compared
    // Sets max height equal to the child with greatest height.
    maxHeight = (aShip->m_left->m_height > aShip->m_right->m_height)
      ? aShip->m_left->m_height : aShip->m_right->m_height;
    // If the parent height is exactly one greater than the tallest child's height.
    if (maxHeight + difference != aShip->m_height){
      aShip->m_height = maxHeight + difference;
    }
  }
  // If both children don't exist.
  else {
    // If both children don't exist it should have a height of 0.
    if (aShip->m_height != 0){
      aShip->m_height =  0;
    }
  }
}


// Name: remove
// Locates the ship with selected id and deletes if it exists.
void Fleet::remove(int id){
  bool removed = false;  // Makes sure the ship id was removed or not.
  // Only removes a ship when the fleet is an AVL or BST.
  if (m_type != SPLAY && m_type != NONE){
    remove(m_root, id, removed);
  }
}

// Name: remove
// Helper recursion function to help remove a chosen ship if exists.
void Fleet::remove(Ship *&aShip, int id, bool &removed){
  // If the ship doesn't exist.
  if (aShip == nullptr){
    return;
  }
  // Moves left if current id is greater than wanted id.
  else if (aShip->m_id > id){
    remove(aShip->m_left, id, removed);
    // Only adjusts height if removal was successful.
    if (removed){
      adjustHeight(aShip);
      // If its an AVL then balance the node.
      if (m_type == AVL){
        partBalance(aShip);
      }
    }
  }
  // Moves right if current id is less than wanted id.
  else if(aShip->m_id < id){
    remove(aShip->m_right, id, removed);
    // Only adjusts height if removal was successful.
    if (removed){
      adjustHeight(aShip);
      // If its an AVL then balance the node.
      if (m_type == AVL){
        partBalance(aShip);
      }
    }
  }
  // If id is found then shift fleet accordingly based on whether there are one or two children.
  // Replaces current ship with the lowest ship in the sub tree on the right if two children.
  else if (aShip->m_left != nullptr && aShip->m_right != nullptr){
    Ship *temp = findMin(aShip->m_right);  // The ship to be copied
    // Copies data from temp.
    aShip->m_id = temp->m_id;
    aShip->m_state = temp->m_state;
    aShip->m_type = temp->m_type;
    // Removes the copied ship from the fleet.
    remove(aShip->m_right, temp->m_id, removed);
    // adjusts height after removal.
    adjustHeight(aShip);
    if (m_type == AVL){
      partBalance(aShip);
    }
  }
  // Deletes the selected node if only one or less children exists.
  else {
    Ship* deleteShip = aShip;  // Ship to be deleted
    // Finds which child is not empty and replaces current ship.
    if (!aShip->m_left){
      aShip = aShip->m_right;
    }
    else {
      aShip = aShip->m_left;
    }
    delete deleteShip;
    removed = true;
  }
}

// Name: findMin
// Recursive helper function that finds the minimum ship id from a sub tree.
Ship* Fleet::findMin(Ship* aShip){
  // Keeps searching until last node on the left is found.
  if (aShip == nullptr || aShip->m_left == nullptr){
    return aShip;
  }
  // Loops until minimum is found.
  else{
    return findMin(aShip->m_left);
  }
}

// Name: Fleet
// Assignment operator that copies a Fleet.
const Fleet & Fleet::operator=(const Fleet & rhs){
  if (rhs.m_root != this->m_root){
    // clears then copies.
    clear();
    this->m_type = rhs.m_type;
    copy(rhs.m_root, this->m_root);
  }
  return *this;
}

// Name: copy
// Recursive helper function to help copy a fleet.
void Fleet::copy(Ship *rhs, Ship *&aShip){
  // Copies if rhs is not empty.
  if (rhs != nullptr){
    aShip = new Ship(rhs->m_id, rhs->m_type, rhs->m_state);
    aShip->m_height = rhs->m_height;
    // move to left
    copy(rhs->m_left, aShip->m_left);
    // move to right
    copy(rhs->m_right, aShip->m_right);
  }
}

// Name: getType
// Returns the type of tree the fleet is.
TREETYPE Fleet::getType() const{
  return m_type;
}


// Name: setType
// Sets the fleet's type.
void Fleet::setType(TREETYPE type){
  TREETYPE prevType = m_type;  // Previous type of fleet.
  // Sets new type if valid.
  if (type == BST || type == AVL || type == NONE || type == SPLAY){
    m_type = type;
    // Balances the tree if new type is AVL and previous one wasn't.
    if ((prevType == BST || prevType == SPLAY) && m_type == AVL){
      Ship *null = nullptr;
      fullBalance(m_root, null);
      m_root = null;
    }
    // Clears the fleet if new type is NONE.
    else if (prevType != NONE && m_type == NONE){
      clear();
    }
  }
}

// Name: convertAVL
// Recursive helper function that balances as it inserts.
void Fleet::convertAVL(Ship *&ship, Ship *&aShip){
  // Inserts node and insertion was successful.
  if (aShip == nullptr){
    // Adds the ship and insertion was successful.
    aShip = ship;
  }
  // If current ship is greater than inserted ship then move to left.
  else if (aShip->m_id > ship->m_id){
    convertAVL(ship, aShip->m_left);
    // Adjusts the height only if insertion was successful
    adjustHeight(aShip);
    partBalance(aShip);
  }
  // If current ship is less than inserted ship then move to right.
  else if (aShip->m_id < ship->m_id){
    convertAVL(ship, aShip->m_right);
    // Adjusts the height only if insertion was successful
    adjustHeight(aShip);
    partBalance(aShip);
  }
  // If current ship has same ID has inserted ship then nothing happens and ends loop.
}

// Name: fullBalance
// Creates a new balanced tree without allocating new data from old tree.
void Fleet::fullBalance(Ship *& aShip, Ship *&newRoot){
  if (aShip != nullptr){
    // Goes to each node of the tree and inserts into new tree.
    fullBalance(aShip->m_left, newRoot);
    fullBalance(aShip->m_right, newRoot);
    // Clears the children of ship before adding.
    aShip->m_right = nullptr;
    aShip->m_left = nullptr;
    convertAVL(aShip, newRoot);
  }
}

void Fleet::dumpTree() const
{
  dump(m_root);
}
void Fleet::dump(Ship* aShip) const{
  if (aShip != nullptr){
    cout << "(";
    dump(aShip->m_left);//first visit the left child
    cout << aShip->m_id << ":" << aShip->m_height;//second visit the node itself
    dump(aShip->m_right);//third visit the right child
    cout << ")";
  }
}
