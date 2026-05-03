#include "fleet.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>
enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL, SHUFFLE};
class Random {
public:
    Random(){}
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor
            m_normdist = std::normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min,max);
        }
        else if (type == UNIFORMREAL) { //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min,(double)max);
        }
        else { //the case of SHUFFLE to generate every number only once
            m_generator = std::mt19937(m_device());
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }
    void init(int min, int max){
        m_min = min;
        m_max = max;
        m_type = UNIFORMINT;
        m_generator = std::mt19937(10);// 10 is the fixed seed value
        m_unidist = std::uniform_int_distribution<>(min,max);
    }
    void getShuffle(vector<int> & array){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the user program creates the vector param and passes here
        // here we populate the vector using m_min and m_max
        for (int i = m_min; i<=m_max; i++){
            array.push_back(i);
        }
        shuffle(array.begin(),array.end(),m_generator);
    }

    void getShuffle(int array[]){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the param array must be of the size (m_max-m_min+1)
        // the user program creates the array and pass it here
        vector<int> temp;
        for (int i = m_min; i<=m_max; i++){
            temp.push_back(i);
        }
        std::shuffle(temp.begin(), temp.end(), m_generator);
        vector<int>::iterator it;
        int i = 0;
        for (it=temp.begin(); it != temp.end(); it++){
            array[i] = *it;
            i++;
        }
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result*100.0)/100.0;
        return result;
    }

    string getRandString(int size){
        // the parameter size specifies the length of string we ask for
        // to use ASCII char the number range in constructor must be set to 97 - 122
        // and the Random type must be UNIFORMINT (it is default in constructor)
        string output = "";
        for (int i=0;i<size;i++){
            output = output + (char)getRandNum();
        }
        return output;
    }

    int getMin(){return m_min;}
    int getMax(){return m_max;}
    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution

};
class Tester{
public:

  // Name: testNormAssign
  // Tests the assignment operator for normal case.
  bool testNormAssign(){
    bool passTest = true;  // If test is passed.
    Random idGen(MINID,MAXID), typeGen(0,4);  // Random variables.
    Fleet team(BST);  // The fleet that will be copied.
    Fleet copy(SPLAY);  // The fleet that will copy.
    int teamSize = 300;  // Size of fleet.
    int ID = 0;  // IDs of the ships.
    SHIPTYPE shipType = DEFAULT_TYPE;  // Type of ship.
    for(int i=0;i<teamSize;i++){
      // Generates random ID.
      ID = idGen.getRandNum();
      shipType = static_cast<SHIPTYPE>(typeGen.getRandNum());
      Ship ship(ID,shipType);  // Ship being created
      // Inserts the ship into the fleet.
      team.insert(ship);
    }
    // Performs assignment operator.
    copy = team;
    // checks if deep copy was made.
    checkCopy(copy.m_root, team.m_root, passTest);
    // Checks if fleet are same type.
    if (copy.m_type != team.m_type){
      passTest = false;
    }
    return passTest;
  }

  // Name: checkCopy
  // Tests to see if the two fleets are deep copies.
  void checkCopy(Ship *&copy, Ship *&original, bool &passTest){
    // If either exists (if one exists the other should as well) check contents.
    if (copy || original){
      // Checks if deep copy.
      if (copy == original || copy->m_id != original->m_id || copy->m_type != original->m_type
          || copy->m_state != original->m_state || copy->m_height != original->m_height){
        passTest = false;
      }
      // Traverses through both fleets.
      checkCopy(copy->m_left, original->m_left, passTest);
      checkCopy(copy->m_right, original->m_right, passTest);
    }
  }

  // Name: testErrorAssign
  // Test if the assignment operator works for error case.
  bool testErrorAssign(){
    bool passTest = true;  // If test is passed.
    Fleet team1, team2;  // Empty objects.
    // Nothing should be copied and program should not have any errors.
    team1 = team2;
    // If both teams are still empty then pass if not then fail.
    if (team1.m_root || team2.m_root || team1.m_type != NONE || team2.m_type != NONE){
      passTest = false;
    }
    return passTest;
  }


  // Name: createFleet
  // Creates a new fleet and populates it.
  Fleet createFleet(TREETYPE type, int teamSize){
    Random idGen(MINID,MAXID), typeGen(0,4);  // Random variables.
    Fleet team(type);  // The fleet that will be returned.
    int ID = 0;  // IDs of the ships.
    SHIPTYPE shipType = DEFAULT_TYPE;  // Type of ship.
    for(int i=0;i<teamSize;i++){
      // Generates random ID.
      ID = idGen.getRandNum();
      shipType = static_cast<SHIPTYPE>(typeGen.getRandNum());
      Ship ship(ID,shipType);  // Ship being created
      // Inserts the ship into the fleet.
      team.insert(ship);
    }
    return team;
  }

  // Name: testAVLInsert
  // Tests to see if AVL insertion balances the fleet.
  bool testAVLInsert(){
    bool passTest = true;  // If the test is passed.
    bool checkHeight = false;  // Whether height should be checked in this test.
    int numShips = 300; // Number of ships inserted.
    Fleet AVLFleet = createFleet(AVL, numShips);  // Creates and inserts 300 ships.
    TREETYPE testType = AVL;  // The property the fleet is tested for.
    // Loops through and test if tree is balanced.
    traverseFleet(AVLFleet.m_root, passTest, testType, checkHeight);
    return passTest;
  }

  // Name: testSortedAVLInsert
  // Tests to see if Fleet main tains BST property after inserting into AVL.
  bool testSortedAVLInsert(){
    bool passTest = true;  // If the test is passed.
    bool checkHeight = false;  // Whether height should be checked in this test.
    int numShips = 300; // Number of ships inserted.
    Fleet AVLFleet = createFleet(AVL, numShips);  // Creates and inserts 300 ships.
    TREETYPE testType = AVL;  // The property the fleet is tested for.
    // Loops through and test if tree is balanced.
    traverseFleet(AVLFleet.m_root, passTest, testType, checkHeight);
    // Continues if previous test was passed.
    if (passTest){
      // Now sets testType to BST so the BST property can be tested.
      testType = BST;
      // Tests the BST property of the fleet.
      traverseFleet(AVLFleet.m_root, passTest, testType, checkHeight);
    }
    return passTest;
  }

  bool testSplayInsert(){
    bool passTest = true;  // If the test is passed.
    bool checkHeight = false;  // Whether height should be checked in this test.
    int teamSize = 300;  // Size of fleet.
    Random idGen(MINID,MAXID), typeGen(0,4);  // Random variables.
    Fleet splayFleet(SPLAY);  // The fleet that will be splayed.
    int ID = 0;  // IDs of the ships.
    SHIPTYPE shipType = DEFAULT_TYPE;  // Type of ship.
    TREETYPE testType = BST;  // Test the BST property.
    // Inserts into the fleet.
    for(int i=0;i<teamSize;i++){
      // Generates random ID.
      ID = idGen.getRandNum();
      shipType = static_cast<SHIPTYPE>(typeGen.getRandNum());
      Ship ship(ID,shipType);  // Ship being created
      // Inserts the ship into the fleet.
      splayFleet.insert(ship);
      // Tests to make sure after every insert the root is the one inserted.
      if (splayFleet.m_root->m_id != ship.m_id){
        passTest = false;
      }
    }
    // If previous test was passed.
    if (passTest){
      // Tests to see if splay maintains BST property.
      traverseFleet(splayFleet.m_root, passTest, testType, checkHeight);
    }
    return passTest;
  }

  // Name: testSplayHeight
  // Tests to see if the heights are correct after splay.
  bool testSplayHeight(){
    bool passTest = true;  // If the test is passed.
    bool checkHeight = true;  // Whether height should be checked in this test.
    int teamSize = 300;  // Size of fleet.
    Random idGen(MINID,MAXID), typeGen(0,4);  // Random variables.
    Fleet splayFleet(SPLAY);  // The fleet that will be splayed.
    int ID = 0;  // IDs of the ships.
    SHIPTYPE shipType = DEFAULT_TYPE;  // Type of ship.
    TREETYPE testType = BST;  // Test the BST property.
    // Inserts into the fleet.
    for(int i=0;i<teamSize;i++){
      // Generates random ID.
      ID = idGen.getRandNum();
      shipType = static_cast<SHIPTYPE>(typeGen.getRandNum());
      Ship ship(ID,shipType);  // Ship being created
      // Inserts the ship into the fleet.
      splayFleet.insert(ship);
      // Tests to make sure after every insert the root is the one inserted.
      if (splayFleet.m_root->m_id != ship.m_id){
        passTest = false;
      }
    }
    // If previous test was passed.
    if (passTest){
      // Tests to see if splay maintains BST property and correct heights.
      traverseFleet(splayFleet.m_root, passTest, testType, checkHeight);
    }
    return passTest;
  }

  // Name: testNormRemoveBST
  // Tests to see if remove works for BST normal case.
  bool testNormRemoveBST(){
    bool passTest = true;  // If the test is passed.
    Random idGen(MINID,MAXID), typeGen(0,4);  // Random variables.
    Fleet team(BST);  // The fleet that will be tested.
    int teamSize = 300;  // Size of fleet.
    int ID = 0, removeID = 0;  // IDs of the ships.
    SHIPTYPE shipType = DEFAULT_TYPE;  // Type of ship.
    for(int i=0;i<teamSize;i++){
      // Generates random ID.
      ID = idGen.getRandNum();
      shipType = static_cast<SHIPTYPE>(typeGen.getRandNum());
      // Sets the ID that will be removed.
      if (i == teamSize / 2) removeID = ID;
      Ship ship(ID,shipType);  // Ship being created
      // Inserts the ship into the fleet.
      team.insert(ship);
    }
    // Removes one ID.
    team.remove(removeID);
    // Checks if ID is still there
    checkID(team.m_root, removeID, passTest);

    return passTest;
  }

  // Name: testEdgeRemoveBST
  // Tests to see if remove for BST edge case.
  bool testEdgeRemoveBST(){
    bool passTest = true;  // If the test is passed.
    Random idGen(MINID,MAXID), typeGen(0,4);  // Random variables.
    Fleet team(BST);  // The fleet that will be tested.
    int ID = 0, removeID = 0;  // The ID added and removed.
    SHIPTYPE shipType = DEFAULT_TYPE;  // Type of ship.
    // Generates random ID.
    ID = idGen.getRandNum();
    removeID = ID;
    shipType = static_cast<SHIPTYPE>(typeGen.getRandNum());
    Ship ship(ID,shipType);  // Ship being created
    // Inserts the ship into the fleet.
    team.insert(ship);
    // Removes the ship
    team.remove(removeID);
    // Checks if ID is still there
    checkID(team.m_root, removeID, passTest);

    return passTest;
  }

  // Name: testAVLRemove
  // Tests if tree is still balanced after removal.
  bool testAVLRemove(){
    bool passTest = true;  // If the test is passed.
    bool checkHeight = false;  // If height will be tested.
    TREETYPE testAVL = AVL;  // Type of tree and if balance will be tested
    TREETYPE testBST = NONE;  // If the BST property will be tested, NONE meaning no.
    // Tests the removal of a balanced tree.
    createRemoveFleet(testAVL, testBST, passTest, checkHeight);

    return passTest;
  }

  // Name: testSortedRemoval
  // Test if tree is sorted after each removal for BST and AVL.
  bool testSortedRemoval(){
    bool passTest = true;  // If the test is passed.
    bool checkHeight = false;  // If height will be tested.
    TREETYPE testAVL = NONE, testBST = BST;  // The types of trees being tested and what tests should be run
    // Checks BST property after removal of a BST tree.
    createRemoveFleet(testAVL, testBST, passTest, checkHeight);
    // Will now test AVL.
    testAVL = AVL;
    createRemoveFleet(testAVL, testBST, passTest, checkHeight);

    return passTest;
  }

  // Name: testRemovalHeight
  // Test if the heights of trees are correct after multiple removals.
  bool testRemovalHeight(){
    bool passTest = true;  // If the test is passed.
    bool checkHeight = true;  // If height will be tested.
    TREETYPE testBST = BST;  // Which tree will be tested.
    TREETYPE testAVL = NONE;  // NONE means AVL property will not be tested.
    // Checks if heights are correct after multiple removals.
    createRemoveFleet(testAVL, testBST, passTest, checkHeight);

    return passTest;
  }

  // Name: createRemoveFleet
  // Creates a fleet with chosen type, removes and checks the conditions.
  void createRemoveFleet(TREETYPE testAVL, TREETYPE testBST, bool &passTest, bool &checkHeight){
    Random idGen(MINID,MAXID), typeGen(0,4);  // Random variables.
    Fleet team(NONE);  // The fleet that will be tested.
    int teamSize = 300, removeAmount = 300;  // Size of fleet and how many to remove.
    int ID = 0, removeIDs[removeAmount] = {};  // IDs of the ships to be added and removed.
    SHIPTYPE shipType = DEFAULT_TYPE;  // Type of ship.
    // Sets the fleet to what ever type is being asked.
    // AVL trees have set priority.
    if (testAVL == AVL){
      team.setType(testAVL);
    }
    else {
      team.setType(testBST);
    }
    // Creates ships to add to fleet.
    for(int i=0;i<teamSize;i++){
      // Generates random ID.
      ID = idGen.getRandNum();
      shipType = static_cast<SHIPTYPE>(typeGen.getRandNum());
      // Sets the ID that will be removed.
      if (i < removeAmount) {
        removeIDs[i] = ID;
      }
      Ship ship(ID,shipType);  // Ship being created
      // Inserts the ship into the fleet.
      team.insert(ship);
    }
    // Removes the ships.
    for (int i = 0; i < removeAmount; i++){
      team.remove(removeIDs[i]);
      if (testAVL == AVL){
        // Checks the balance state after each removal.
        traverseFleet(team.m_root, passTest, testAVL, checkHeight);
      }
      if (testBST == BST){
        // Checks if the fleet is sorted after each removal.
        traverseFleet(team.m_root, passTest, testBST, checkHeight);
      }
    }
  }

  // Name: checkID
  // Loops through to see if ID is there or not.
  void checkID(Ship *&aShip, int ID, bool notExists){
    if (aShip != nullptr){
      // Traverses through fleet.
      checkID(aShip->m_left, ID, notExists);
      checkID(aShip->m_right, ID, notExists);
      // If ID is still there then test has failed.
      if (aShip->m_id == ID){
        notExists = false;
      }
    }
  }

  // Name: testHeight
  // Tests to see if the height of a ship is correct.
  void testHeight(Ship *&aShip, bool &correctHeight){
    int difference = 1;  // The correct difference between parent and child height.
    // If left child exists while right child doesn't.
    if (aShip->m_left && !aShip->m_right){
      // If the parent height is exactly one greater than child height.
      if (aShip->m_left->m_height + difference != aShip->m_height){
        correctHeight = false;;
      }
    }
    // If right child exists while left child doesn't.
    else if(aShip->m_right && !aShip->m_left){
      // If the parent height is exactly one greater than child height.
      if (aShip->m_right->m_height + difference != aShip->m_height){
        correctHeight = false;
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
          correctHeight = false;
        }
    }
    // If both children don't exist.
    else {
      // If both children don't exist it should have a height of 0.
      if (aShip->m_height != 0){
        correctHeight = false;
      }
    }
  }

  // Name: traverseFleet
  // Loops the fleet and tests based on the type of tree.
  void traverseFleet(Ship *&aShip, bool &conditional, TREETYPE &testType, bool checkHeight){
    if (aShip != nullptr){
      traverseFleet(aShip->m_left, conditional, testType, checkHeight);
      traverseFleet(aShip->m_right, conditional, testType, checkHeight);
      // If tree is AVL checks the balance.
      if (testType == AVL){
        testBalance(aShip, conditional);
      }
      // If the fleet is BST check if it sorted.
      else if (testType == BST){
        testSorted(aShip, conditional);
      }
      if (conditional){
        // Checks height if neccessary.
        if (checkHeight){
          testHeight(aShip, conditional);
        }
      }
    }
  }

  // Name: testBalance
  // Helper function that checks if the fleet is balanced.
  void testBalance(Ship *&aShip, bool &balanced){
    int maxDiff = 1;  // Maximum difference between children heights.
    int leftHt1 = -1, rightHt1 = -1;  // Heights of the children, -1 is height of nullptr.
    // Gets the height of the children if they exists, if not then height is -1.
    if (aShip->m_left){
        leftHt1 = aShip->m_left->m_height;
    }
    if (aShip->m_right){
        rightHt1 = aShip->m_right->m_height;
    }
    if (abs(leftHt1 - rightHt1) > maxDiff){
      balanced = false;
    }
  }

  // Name: testSorted
  // Helper function that checks if the fleet is sorted.
  void testSorted(Ship *&aShip, bool &sorted){
    int leftID = -1, rightID = -1;  // The id's of the children, -1 if child is nullptr.
    // Gets the ID's of the children if they exist, if not then ID is -1.
    if (aShip->m_left){
      leftID = aShip->m_left->m_id;
    }
    if (aShip->m_right){
      rightID = aShip->m_right->m_id;
    }
    // Makes sure the sub tree is sorted.
    if ((leftID != -1 && leftID >= aShip->m_id) || (rightID != -1 && rightID <= aShip->m_id)){
      sorted = false;
    }
  }

};

int main(){
  Tester myTest;  // Tester object

  // Tests assignment operator for normal case.
  cout << "Normal Assignment Operator Test: ";
  if (myTest.testNormAssign()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests assignment operator for error case.
  cout << "Error Assignment Operator Test: ";
  if (myTest.testErrorAssign()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }


  // Tests inserting into AVL tree.
  cout << "AVL Insert Test: ";
  if (myTest.testAVLInsert()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests is fleet maintains BST properties after AVL inserting.
  cout << "AVL Sorted After Insert Test: ";
  if (myTest.testSortedAVLInsert()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests to see if splay works and maintains BST properties.
  cout << "Splay Insert Test: ";
  if (myTest.testSplayInsert()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests to see if heights are correct after splay insertion.
  cout << "Splay Height Test: ";
  if (myTest.testSplayHeight()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests remove for normal BST case
  cout << "Normal BST Remove Test: ";
  if (myTest.testNormRemoveBST()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests remove for edge BST case
  cout << "Edge BST Remove Test: ";
  if (myTest.testEdgeRemoveBST()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests multiple removes for AVL.
  cout << "Multiple Remove AVL Test: ";
  if (myTest.testAVLRemove()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests BST property after multiple removes for AVL and BST.
  cout << "Multiple Remove Sorted Test: ";
  if (myTest.testSortedRemoval()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  // Tests height after multiple removes for BST.
  cout << "Multiple Remove Height Test: ";
  if (myTest.testRemovalHeight()){
    cout << "Passed\n";
  }
  else {
    cout << "Failed\n";
  }

  return 0;
}
